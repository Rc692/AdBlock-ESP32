$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$testRoot = $PSScriptRoot
$generated = Join-Path $env:TEMP 'adblock-esp32-host-tests'
New-Item -ItemType Directory -Force -Path $generated | Out-Null

$sourceHeader = Get-Content (Join-Path $repo 'dns_rewrites.h') -Raw
$expectedInclude = '#include "config.h"'
if ([regex]::Matches($sourceHeader, [regex]::Escape($expectedInclude)).Count -ne 1) {
  throw 'dns_rewrites.h include shape changed; refusing to generate a modified test copy.'
}
$hostHeader = $sourceHeader.Replace($expectedInclude, '#include "host_config.h"')
$hostHeaderPath = Join-Path $generated 'dns_rewrites_host.h'
Set-Content -LiteralPath $hostHeaderPath -Value $hostHeader -Encoding utf8

# Compile the production DNS packet and rewrite methods verbatim from dns_server.h.
# The host class supplies only the hardware fields/call seams needed by those methods.
$dnsServerSource = Get-Content (Join-Path $repo 'dns_server.h') -Raw
$methodSignatures = @(
  'static bool appendWireName(', 'static bool decodeWireName(', 'static bool appendRewriteRecord(',
  'void setRewriteHeader(', 'void sendRewriteNoData(', 'void sendRewriteFailure(',
  'bool validateRewriteQuestion(', 'bool parseQuestion(', 'int buildRewriteUpstreamQuery(',
  'bool composeRewriteUpstreamReply(', 'void sendRewriteServFail(', 'bool forwardRewriteTarget(',
  'bool tryHandleDnsRewrite(', 'void clearCache('
)
$methodBodies = [System.Collections.Generic.List[string]]::new()
foreach ($signature in $methodSignatures) {
  $start = $dnsServerSource.IndexOf($signature, [StringComparison]::Ordinal)
  if ($start -lt 0) { throw "Production DNS method not found: $signature" }
  $open = $dnsServerSource.IndexOf('{', $start)
  if ($open -lt 0) { throw "Production DNS method has no body: $signature" }
  $depth = 0; $close = -1
  for ($i = $open; $i -lt $dnsServerSource.Length; $i++) {
    if ($dnsServerSource[$i] -eq '{') { $depth++ }
    elseif ($dnsServerSource[$i] -eq '}') { $depth--; if ($depth -eq 0) { $close = $i; break } }
  }
  if ($close -lt 0) { throw "Production DNS method has unbalanced braces: $signature" }
  $methodBodies.Add($dnsServerSource.Substring($start, $close - $start + 1))
}
Set-Content -LiteralPath (Join-Path $generated 'dns_server_methods.inc') -Value ($methodBodies -join "`r`n`r`n") -Encoding utf8

$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vsPath = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vsPath) { throw 'MSVC C++ x64 workload not found. Install Visual Studio Build Tools first.' }
$vsDevCmd = Join-Path $vsPath 'Common7\Tools\VsDevCmd.bat'
$exe = Join-Path $generated 'dns-rewrites-host-tests.exe'
$source = Join-Path $testRoot 'dns_rewrites_host_tests.cpp'
$includeDir = $testRoot
$command = 'call "' + $vsDevCmd + '" -arch=x64 && cl /nologo /std:c++17 /EHsc /W4 /I"' + $includeDir + '" /I"' + $generated + '" /I"' + $repo + '" "' + $source + '" /Fo:"' + (Join-Path $generated 'dns_rewrites_host_tests.obj') + '" /Fe:"' + $exe + '" /link Ws2_32.lib && "' + $exe + '"'
& $env:ComSpec /d /c $command
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
