param([switch]$IncludeHeltecBuild)

$ErrorActionPreference = 'Stop'
$moduleRoot = Split-Path -Parent $PSScriptRoot
$runStamp = (Get-Date).ToUniversalTime().ToString('yyyyMMddTHHmmssZ')
$evidenceDir = Join-Path $moduleRoot ('docs\test_evidence\windows\' + $runStamp)
$nativeDir = Join-Path $moduleRoot 'build\native'
New-Item -ItemType Directory -Force -Path $evidenceDir, $nativeDir | Out-Null

# Refresh this process only; no stored PATH or execution policy is changed.
$env:Path = "$env:SystemRoot\System32;$env:SystemRoot;C:\msys64\ucrt64\bin;" +
    [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' +
    [Environment]::GetEnvironmentVariable('Path', 'User')

function Invoke-Recorded {
    param([string]$Executable, [string[]]$Arguments, [string]$LogName)
    $logPath = Join-Path $evidenceDir $LogName
    @(
        'Source: command executed in this Windows PowerShell session.'
        ('UTC start: ' + (Get-Date).ToUniversalTime().ToString('o'))
        ('Executable: ' + $Executable)
        ('Arguments: ' + ($Arguments -join ' '))
        '--- command output ---'
    ) | Out-File -LiteralPath $logPath -Encoding utf8

    $previousPreference = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    try {
        $captured = @(& $Executable @Arguments 2>&1)
        $commandExitCode = $LASTEXITCODE
    } finally {
        $ErrorActionPreference = $previousPreference
    }
    foreach ($line in $captured) {
        $textLine = [string]$line
        Write-Host $textLine
        $textLine | Out-File -LiteralPath $logPath -Append -Encoding utf8
    }
    ('Exit code: ' + $commandExitCode) |
        Out-File -LiteralPath $logPath -Append -Encoding utf8
    if ($commandExitCode -ne 0) {
        throw "Command failed. See $logPath"
    }
}

$compiler = (Get-Command 'g++.exe' -ErrorAction Stop).Source
Push-Location $moduleRoot
try {
    @(
        ('UTC run: ' + (Get-Date).ToUniversalTime().ToString('o'))
        ('Platform: ' + [Environment]::OSVersion.VersionString)
        ('PowerShell: ' + $PSVersionTable.PSVersion.ToString())
        'Sensor and evaluation sources: existing module; no hardware is accessed by laptop tests.'
    ) | Out-File (Join-Path $evidenceDir 'environment.txt') -Encoding utf8

    Invoke-Recorded -Executable $compiler -Arguments @('--version') -LogName 'compiler_version.txt'
    Invoke-Recorded -Executable $compiler -Arguments @(
        '-std=c++17', '-Wall', '-Wextra',
        'src/temperature.cpp', 'tests/test_temperature.cpp',
        '-o', 'build/native/test_temperature.exe'
    ) -LogName 'evaluation_compile.txt'
    Invoke-Recorded -Executable (Join-Path $nativeDir 'test_temperature.exe') -Arguments @() -LogName 'evaluation_run.txt'

    Invoke-Recorded -Executable $compiler -Arguments @(
        '-std=c++17', '-Wall', '-Wextra', '-I', 'tests/fakes',
        'src/temperature.cpp', 'src/ds18b20_sensor.cpp', 'tests/test_sensor.cpp',
        '-o', 'build/native/test_sensor.exe'
    ) -LogName 'sensor_compile.txt'
    Invoke-Recorded -Executable (Join-Path $nativeDir 'test_sensor.exe') -Arguments @() -LogName 'sensor_run.txt'

    if ($IncludeHeltecBuild) {
        $arduino = (Get-Command 'arduino-cli.exe' -ErrorAction Stop).Source
        Invoke-Recorded -Executable $arduino -Arguments @('version') -LogName 'arduino_version.txt'
        Invoke-Recorded -Executable $arduino -Arguments @('core', 'list') -LogName 'board_packages.txt'
        Invoke-Recorded -Executable $arduino -Arguments @('lib', 'list') -LogName 'libraries.txt'
        Invoke-Recorded -Executable $arduino -Arguments @(
            'compile', '--fqbn', 'Heltec-esp32:esp32:heltec_wifi_lora_32_V3',
            '--build-path', 'build/heltec', '.'
        ) -LogName 'heltec_compile.txt'
    }

    Write-Host "Verification completed. Evidence: $evidenceDir"
    if (-not $IncludeHeltecBuild) {
        Write-Host 'Heltec build was not requested.'
    }
} finally {
    Pop-Location
}
