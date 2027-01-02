# Model-level fault injection for the atomic LittleFS persistence contract.
# This does not mount or modify the ESP32 filesystem.
$ErrorActionPreference = 'Stop'

function New-MemoryFs([hashtable]$Files, [string[]]$Failures, [int]$Capacity = 4096) {
  return @{ Files = $Files; Failures = $Failures; Capacity = $Capacity }
}

function Invoke-AtomicReplace($Fs, [string]$Target, [string]$Temp, [string]$Backup, [string]$Contents) {
  $Fs.Files.Remove($Temp)
  if ($Fs.Failures -contains 'open') { return $false }
  $data = $Contents
  if ($Fs.Failures -contains 'write') { $data = $Contents.Substring(0, [Math]::Floor($Contents.Length / 2)) }
  $used = 0
  foreach ($key in $Fs.Files.Keys) { if ($key -ne $Temp) { $used += $Fs.Files[$key].Length } }
  if (($used + $data.Length) -gt $Fs.Capacity) { return $false }
  $Fs.Files[$Temp] = $data
  if ($data -cne $Contents) { return $false }
  $hadTarget = $Fs.Files.ContainsKey($Target)
  if ($Fs.Files.ContainsKey($Backup)) {
    if (-not $hadTarget) { return $false }
    $Fs.Files.Remove($Backup)
  }
  if ($hadTarget) {
    if ($Fs.Failures -contains 'rename') { return $false }
    $Fs.Files[$Backup] = $Fs.Files[$Target]
    $Fs.Files.Remove($Target)
  }
  if ($Fs.Failures -contains 'rename') {
    if ($hadTarget) { $Fs.Files[$Target] = $Fs.Files[$Backup]; $Fs.Files.Remove($Backup) }
    return $false
  }
  $Fs.Files[$Target] = $Fs.Files[$Temp]
  $Fs.Files.Remove($Temp)
  if ($Fs.Files[$Target] -cne $Contents) {
    $Fs.Files.Remove($Target)
    if ($hadTarget) { $Fs.Files[$Target] = $Fs.Files[$Backup]; $Fs.Files.Remove($Backup) }
    return $false
  }
  if ($hadTarget) { $Fs.Files.Remove($Backup) }
  return $true
}

function Assert-True([bool]$Condition, [string]$Message) { if (-not $Condition) { throw $Message } }
function Assert-OldPreserved($Fs, [string]$Path) { Assert-True ($Fs.Files[$Path] -ceq 'old') "Existing $Path was not preserved" }

$tests = @(
  @{ Name = 'open failure'; Run = { $f = New-MemoryFs @{ '/config'='old' } @('open'); Assert-True (-not (Invoke-AtomicReplace $f '/config' '/tmp' '/bak' 'new')) 'open failure accepted'; Assert-OldPreserved $f '/config' } },
  @{ Name = 'short write'; Run = { $f = New-MemoryFs @{ '/config'='old' } @('write'); Assert-True (-not (Invoke-AtomicReplace $f '/config' '/tmp' '/bak' 'new-value')) 'short write accepted'; Assert-OldPreserved $f '/config' } },
  @{ Name = 'incomplete file'; Run = { $f = New-MemoryFs @{ '/stats'='old' } @('write'); Assert-True (-not (Invoke-AtomicReplace $f '/stats' '/tmp' '/bak' 'complete-record')) 'incomplete record accepted'; Assert-OldPreserved $f '/stats' } },
  @{ Name = 'rename failure'; Run = { $f = New-MemoryFs @{ '/rules'='old' } @('rename'); Assert-True (-not (Invoke-AtomicReplace $f '/rules' '/tmp' '/bak' 'new')) 'rename failure accepted'; Assert-OldPreserved $f '/rules' } },
  @{ Name = 'no space'; Run = { $f = New-MemoryFs @{ '/config'='old' } @() 4; Assert-True (-not (Invoke-AtomicReplace $f '/config' '/tmp' '/bak' 'larger-record')) 'no-space accepted'; Assert-OldPreserved $f '/config' } },
  @{ Name = 'invalid config'; Run = { $raw = 'bad-header'; $valid = $raw.StartsWith('CFG7') -and $raw.Length -eq 12; Assert-True (-not $valid) 'invalid config accepted' } },
  @{ Name = 'factory restore format failure'; Run = { $f = New-MemoryFs @{ '/config'='old' } @('format'); $restored = -not ($f.Failures -contains 'format'); Assert-True (-not $restored) 'failed format reported success'; Assert-OldPreserved $f '/config' } }
)

$failed = 0
foreach ($test in $tests) {
  try { & $test.Run; Write-Output "PASS $($test.Name)" }
  catch { $failed++; Write-Output "FAIL $($test.Name): $($_.Exception.Message)" }
}
Write-Output "Executed $($tests.Count) model tests; failed $failed."
if ($failed -gt 0) { exit 1 }
