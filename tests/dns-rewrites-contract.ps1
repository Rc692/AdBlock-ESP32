# Contract tests for DNS Rewrite selection and resolution policy.
# This is a host-side behavioral model; packet construction still needs firmware/hardware validation.
$ErrorActionPreference = 'Stop'

function New-Rule([string]$name, [string]$type, [string]$target, [string]$match = 'exact', [bool]$enabled = $true) {
  return @{ Name = $name.ToLowerInvariant(); Type = $type; Target = $target; Match = $match; Enabled = $enabled }
}
function Select-Pattern([array]$Rules, [string]$Name) {
  $Name = $Name.ToLowerInvariant()
  $exact = @($Rules | Where-Object { $_.Enabled -and $_.Match -eq 'exact' -and $_.Name -eq $Name })
  if ($exact.Count) { return $exact[0] }
  $matches = @($Rules | Where-Object {
    $_.Enabled -and $_.Match -eq 'wildcard' -and $Name.Length -gt ($_.Name.Length + 1) -and
    $Name.EndsWith('.' + $_.Name, [StringComparison]::OrdinalIgnoreCase)
  } | Sort-Object { $_.Name.Length } -Descending)
  if ($matches.Count) { return $matches[0] }
  return $null
}
function Resolve-Model([array]$Rules, [string]$Name, [string]$Type, [hashtable]$Cache = @{}, [string[]]$Blocked = @()) {
  if ($Blocked -contains $Name) { return @{ Kind = 'Blocked'; Chain = @() } }
  $selected = Select-Pattern $Rules $Name
  if (-not $selected) {
    if ($Cache.ContainsKey("$Name|$Type")) { return @{ Kind = 'Cache'; Value = $Cache["$Name|$Type"]; Chain = @() } }
    return @{ Kind = 'Upstream'; Name = $Name; Type = $Type; Chain = @() }
  }
  $chain = [System.Collections.Generic.List[string]]::new()
  $seen = [System.Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
  $current = $Name
  for ($depth = 0; $depth -le 8; $depth++) {
    if (-not $seen.Add($current)) { return @{ Kind = 'ServFail'; Chain = @($chain) } }
    $pattern = Select-Pattern $Rules $current
    if (-not $pattern) {
      if ($chain.Count) { return @{ Kind = 'Upstream'; Name = $current; Type = $Type; Chain = @($chain) } }
      return @{ Kind = 'Upstream'; Name = $Name; Type = $Type; Chain = @() }
    }
    $cname = @($Rules | Where-Object { $_.Enabled -and $_.Name -eq $pattern.Name -and $_.Match -eq $pattern.Match -and $_.Type -eq 'CNAME' })
    if ($cname.Count) {
      $chain.Add("$current>$($cname[0].Target)")
      $current = $cname[0].Target.ToLowerInvariant()
      if ($Type -eq 'CNAME' -and -not (Select-Pattern $Rules $current)) { return @{ Kind = 'Answer'; Chain = @($chain); Value = 'CNAME' } }
      continue
    }
    $address = @($Rules | Where-Object { $_.Enabled -and $_.Name -eq $pattern.Name -and $_.Match -eq $pattern.Match -and $_.Type -eq $Type })
    if ($address.Count) { return @{ Kind = 'Answer'; Value = $address[0].Target; Chain = @($chain) } }
    return @{ Kind = 'NODATA'; Chain = @($chain) }
  }
  return @{ Kind = 'ServFail'; Chain = @($chain) }
}
function Assert-Equal($Actual, $Expected, [string]$Name) {
  if ($Actual -cne $Expected) { throw "$Name expected '$Expected', got '$Actual'" }
  Write-Output "PASS $Name"
}

$rules = @(
  (New-Rule 'example.test' 'A' '192.0.2.10'),
  (New-Rule 'example.test' 'AAAA' '2001:db8::10'),
  (New-Rule 'example.test' 'CNAME' 'invalid.test' 'exact' $false),
  (New-Rule 'wild.test' 'A' '192.0.2.20' 'wildcard'),
  (New-Rule 'deep.wild.test' 'A' '192.0.2.30' 'wildcard'),
  (New-Rule 'host.wild.test' 'A' '192.0.2.40' 'exact'),
  (New-Rule 'alias.test' 'CNAME' 'example.test'),
  (New-Rule 'external.test' 'CNAME' 'outside.test'),
  (New-Rule 'loop-a.test' 'CNAME' 'loop-b.test'),
  (New-Rule 'loop-b.test' 'CNAME' 'loop-a.test')
)

Assert-Equal (Resolve-Model $rules 'example.test' 'A').Value '192.0.2.10' 'A rewrite'
Assert-Equal (Resolve-Model $rules 'example.test' 'AAAA').Value '2001:db8::10' 'AAAA rewrite'
Assert-Equal (Resolve-Model $rules 'example.test' 'MX').Kind 'NODATA' 'NODATA for missing family/type'
Assert-Equal (Select-Pattern $rules 'host.wild.test').Name 'host.wild.test' 'exact beats wildcard'
Assert-Equal (Resolve-Model $rules 'a.b.wild.test' 'A').Value '192.0.2.20' 'recursive wildcard'
Assert-Equal (Select-Pattern $rules 'x.deep.wild.test').Name 'deep.wild.test' 'longest wildcard suffix'
Assert-Equal (Select-Pattern $rules 'wild.test') $null 'wildcard excludes apex'
Assert-Equal (Resolve-Model $rules 'alias.test' 'A').Value '192.0.2.10' 'local CNAME chain to A'
Assert-Equal (Resolve-Model $rules 'external.test' 'A').Name 'outside.test' 'CNAME target upstream'
Assert-Equal (Resolve-Model $rules 'external.test' 'A').Kind 'Upstream' 'upstream on unmatched CNAME target'
Assert-Equal (Resolve-Model $rules 'loop-a.test' 'A').Kind 'ServFail' 'CNAME cycle rejected'
$cache = @{ 'plain.test|A' = '192.0.2.55' }
Assert-Equal (Resolve-Model $rules 'plain.test' 'A' $cache).Kind 'Cache' 'cache for non-rewrite'
Assert-Equal (Resolve-Model $rules 'example.test' 'A' @{ 'example.test|A' = '192.0.2.99' }).Value '192.0.2.10' 'rewrite before cache'
Assert-Equal (Resolve-Model $rules 'example.test' 'A' @{} @('example.test')).Kind 'Blocked' 'block before rewrite'
Assert-Equal (Resolve-Model $rules 'plain.test' 'A').Kind 'Upstream' 'unmatched query to upstream'

function Assert-Source([string]$Path, [string]$Pattern, [string]$Name) {
  $source = Get-Content (Join-Path $PSScriptRoot $Path) -Raw
  if ($source -notmatch $Pattern) { throw "Missing integration contract: $Name" }
  Write-Output "PASS static $Name"
}
function Assert-Order([string]$Path, [string[]]$Patterns, [string]$Name) {
  $source = Get-Content (Join-Path $PSScriptRoot $Path) -Raw
  $handlerStart = $source.IndexOf('void handleClientPacket', [StringComparison]::Ordinal)
  if ($handlerStart -ge 0) { $source = $source.Substring($handlerStart) }
  $previous = -1
  foreach ($pattern in $Patterns) {
    $index = $source.IndexOf($pattern, [StringComparison]::Ordinal)
    if ($index -le $previous) { throw "Incorrect integration order: $Name at '$pattern'" }
    $previous = $index
  }
  Write-Output "PASS static $Name"
}

Assert-Order '../dns_server.h' @('if (isBlockedStatus(matchResult))', 'getSafeRedirectIp(domain, safeIp)',
  'tryHandleDnsRewrite(', 'tryServeFromCache(domain, qtype', 'enqueueDohJob(cip, cport') 'DNS precedence and upstream fallback'
Assert-Source '../dns_rewrites.h' 'FsPersistence::replace\(LittleFS, "/rewrites\.txt"' 'atomic rewrite persistence'
Assert-Source '../dns_rewrites.h' 'file\.size\(\) > DNS_REWRITE_FILE_MAX' 'bounded persistence input'
Assert-Source '../dns_rewrites.h' 'validStagedCname\(i\)' 'load-time CNAME graph validation'
Assert-Source '../web_server.h' 'gWebServer\.on\("/api/rewrites", HTTP_GET, handleGetRewrites\)' 'authenticated GET route'
Assert-Source '../web_server.h' 'if \(!requireAuth\(true\)\) return;' 'mutations use auth and CSRF guard'
Assert-Source '../ui-prototype/scripts/rewrites.js' 'if \(!state\.ready\).*Conecte o firmware' 'offline UI blocks mutations'
Assert-Source '../ui-prototype/scripts/rewrites.js' "postForm\('/api/rewrites/(add|edit|toggle|delete)'" 'UI uses implemented mutation endpoints'
