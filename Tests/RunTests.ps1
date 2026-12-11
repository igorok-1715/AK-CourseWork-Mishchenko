Set-Location $PSScriptRoot

$assembler = "..\x64\Debug\Assembler.exe"
$simulator = "..\x64\Debug\Simulator.exe"

$expected = @{
    1  = @{BR=19; R4=5; R5=4; R6=16; PC=18; Count=12}
    2  = @{R3=42}
    3  = @{R3=65527}
    4  = @{R2=123}
    5  = @{R3=0; Count=4}
    6  = @{R2=3; Count=3}
    7  = @{PC=3; Count=3}
    8  = @{R3=13107}
    9  = @{R1=7; R2=12; R3=19}
    10 = @{R1=3; R2=65515; R3=65529}
    11 = @{R3=8}
    12 = @{R3=6}
    13 = @{R3=1; R4=0; R5=0}
    14 = @{R3=0; Count=4}
    15 = @{R3=0; Count=4}
    16 = @{R3=65531; R4=4; CF=0}
    17 = @{CF=1}
    18 = @{R3=32770; CF=1}
    19 = @{R3=0; R5=32768; R6=32768}
    20 = @{R3=18; R4=5; R5=3; R6=12; R7=65532; CF=1}
}

if (!(Test-Path $assembler) -or !(Test-Path $simulator)) {
    Write-Host "Build Assembler and Simulator first!" -ForegroundColor Red
    exit 1
}

New-Item -ItemType Directory -Path "Results" -Force | Out-Null

$passed = 0
$failed = 0
$summary = @()

Write-Host "=============================================="
Write-Host "       COMPUTER ARCHITECTURE - VARIANT 15"
Write-Host "          Mishchenko I. V. KI-303"
Write-Host "             AUTOMATED TESTING"
Write-Host "=============================================="

for ($i = 1; $i -le 20; $i++) {

    $name = "test{0:D2}" -f $i
    $asm = "$name.asm"
    $mc = "$name.mc"

    $assembly = & $assembler $asm $mc 2>&1
    $assemblyExit = $LASTEXITCODE

    $assembly | Out-File "Results\$name-assembler.txt"

    if ($assemblyExit -ne 0) {
        Write-Host "$name : ASSEMBLY FAILED" -ForegroundColor Red
        $summary += "$name : ASSEMBLY FAILED"
        $failed++
        continue
    }

    $simulation = & $simulator $mc 2>&1
    $simulationExit = $LASTEXITCODE

    $simulation | Out-File "Results\$name-simulator.txt"

    $output = $simulation -join "`n"

    if ($simulationExit -ne 0 -or
        $output -notmatch "SIMULATION COMPLETED SUCCESSFULLY") {

        Write-Host "$name : SIMULATION FAILED" -ForegroundColor Red
        $summary += "$name : SIMULATION FAILED"
        $failed++
        continue
    }

    $state = @{}

    $matchesFound = [regex]::Matches(
        $output,
        '(?m)^\s*(R[0-7]|PC|IR|BR|CF):\s*(\d+)'
    )

    foreach ($m in $matchesFound) {
        $state[$m.Groups[1].Value] = [int]$m.Groups[2].Value
    }

    $countMatch = [regex]::Match(
        $output,
        'Total instructions executed:\s*(\d+)'
    )

    if ($countMatch.Success) {
        $state["Count"] = [int]$countMatch.Groups[1].Value
    }

    $errors = @()

    foreach ($key in $expected[$i].Keys) {

        $want = $expected[$i][$key]

        if (!$state.ContainsKey($key)) {
            $errors += "$key is missing"
        }
        elseif ($state[$key] -ne $want) {
            $actual = $state[$key]
            $errors += "$key expected=$want actual=$actual"
        }
    }

    if ($errors.Count -eq 0) {
        Write-Host "$name : PASSED" -ForegroundColor Green
        $summary += "$name : PASSED"
        $passed++
    }
    else {
        Write-Host "$name : FAILED" -ForegroundColor Red
        $summary += "$name : FAILED"

        foreach ($errorText in $errors) {
            Write-Host "  $errorText" -ForegroundColor Yellow
            $summary += "  $errorText"
        }

        $failed++
    }
}

Write-Host "=============================================="
Write-Host "Total tests: 20"
Write-Host "Passed: $passed" -ForegroundColor Green
Write-Host "Failed: $failed" -ForegroundColor Red
Write-Host "=============================================="

$summary += "Total tests: 20"
$summary += "Passed: $passed"
$summary += "Failed: $failed"

if ($failed -eq 0) {
    Write-Host "FINAL RESULT: ALL TESTS PASSED" -ForegroundColor Green
    $summary += "FINAL RESULT: ALL TESTS PASSED"
    $summary | Out-File "Results\Summary.txt"
    exit 0
}
else {
    Write-Host "FINAL RESULT: TESTS FAILED" -ForegroundColor Red
    $summary += "FINAL RESULT: TESTS FAILED"
    $summary | Out-File "Results\Summary.txt"
    exit 1
}
