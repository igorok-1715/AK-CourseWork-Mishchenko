Set-Location $PSScriptRoot

$assembler = "..\x64\Debug\Assembler.exe"
$simulator = "..\x64\Debug\Simulator.exe"

if (!(Test-Path $assembler) -or !(Test-Path $simulator)) {
    Write-Host "Build Assembler and Simulator first!" -ForegroundColor Red
    exit 1
}

$tests = @(

    @{
        Name = "error01"
        Description = "Division by zero"
        Stage = "Simulator"
        Code = "LW 0 1 a`nDIV 1 0 2`nHALT`na .fill 10"
    }

    @{
        Name = "error02"
        Description = "Memory address out of range"
        Stage = "Simulator"
        Code = "LW 0 1 128`nHALT"
    }

    @{
        Name = "error03"
        Description = "Unknown operation"
        Stage = "Assembler"
        Code = "UNKNOWN 1 2 3`nHALT"
    }

    @{
        Name = "error04"
        Description = "Invalid register"
        Stage = "Assembler"
        Code = "ADD 1 8 3`nHALT"
    }

    @{
        Name = "error05"
        Description = "Duplicate label"
        Stage = "Assembler"
        Code = "HALT`na .fill 10`na .fill 20"
    }

    @{
        Name = "error06"
        Description = "Undefined label"
        Stage = "Assembler"
        Code = "LW 0 1 absent`nHALT"
    }

    @{
        Name = "error07"
        Description = "Invalid operand count"
        Stage = "Assembler"
        Code = "ADD 1 2`nHALT"
    }

    @{
        Name = "error08"
        Description = "Program exceeds memory"
        Stage = "Assembler"
        Code = (("NOOP`n" * 128) + "HALT")
    }

    @{
        Name = "error09"
        Description = "Signed division overflow"
        Stage = "Simulator"
        Code = "LW 0 1 a`nLW 0 2 b`nXIDIV 1 2 3`nHALT`na .fill -32768`nb .fill -1"
    }

    @{
        Name = "error10"
        Description = "Invalid bit position"
        Stage = "Simulator"
        Code = "LW 0 1 a`nLW 0 2 bit`nBT 1 2`nHALT`na .fill 5`nbit .fill 16"
    }

    @{
        Name = "error11"
        Description = "Invalid label"
        Stage = "Assembler"
        Code = ": ADD 1 2 3`nHALT"
    }
)

New-Item -ItemType Directory -Path "ErrorTests" -Force | Out-Null
New-Item -ItemType Directory -Path "ErrorResults" -Force | Out-Null

$passed = 0
$failed = 0
$summary = @()

Write-Host "=================================================="
Write-Host "         COMPUTER ARCHITECTURE - VARIANT 15"
Write-Host "            Mishchenko I. V. KI-303"
Write-Host "               NEGATIVE TESTING"
Write-Host "=================================================="

foreach ($test in $tests) {

    $name = $test.Name
    $asm = "ErrorTests\$name.asm"
    $mc = "ErrorTests\$name.mc"

    Set-Content -Path $asm -Value $test.Code -Encoding ASCII

    if (Test-Path $mc) {
        Remove-Item $mc
    }

    $assembly = & $assembler $asm $mc 2>&1
    $assemblyExit = $LASTEXITCODE
    $assemblyText = $assembly -join "`n"

    $assembly | Out-File "ErrorResults\$name-assembler.txt"

    $success = $false

    if ($test.Stage -eq "Assembler") {

        $success = (
            $assemblyExit -ne 0 -and
            $assemblyText -match "ASSEMBLY ERROR" -and
            $assemblyText -match [regex]::Escape($test.Description)
        )
    }
    elseif ($assemblyExit -eq 0 -and (Test-Path $mc)) {

        $simulation = & $simulator $mc 2>&1
        $simulationExit = $LASTEXITCODE
        $simulationText = $simulation -join "`n"

        $simulation | Out-File "ErrorResults\$name-simulator.txt"

        $success = (
            $simulationExit -ne 0 -and
            $simulationText -match "SIMULATION ERROR" -and
            $simulationText -match [regex]::Escape($test.Description)
        )
    }

    if ($success) {

        $message = "$name : PASSED - $($test.Description)"

        Write-Host $message -ForegroundColor Green

        $summary += $message
        $passed++
    }
    else {

        $message = "$name : FAILED - $($test.Description)"

        Write-Host $message -ForegroundColor Red

        $summary += $message
        $failed++
    }
}

Write-Host "=================================================="
Write-Host "Total negative tests: $($tests.Count)"
Write-Host "Passed: $passed" -ForegroundColor Green
Write-Host "Failed: $failed" -ForegroundColor Red
Write-Host "=================================================="

$summary += "Total negative tests: $($tests.Count)"
$summary += "Passed: $passed"
$summary += "Failed: $failed"

if ($failed -eq 0) {

    Write-Host "FINAL RESULT: ALL ERROR TESTS PASSED" -ForegroundColor Green

    $summary += "FINAL RESULT: ALL ERROR TESTS PASSED"
    $summary | Out-File "ErrorResults\Summary.txt"

    exit 0
}
else {

    Write-Host "FINAL RESULT: SOME TESTS FAILED" -ForegroundColor Red

    $summary += "FINAL RESULT: SOME TESTS FAILED"
    $summary | Out-File "ErrorResults\Summary.txt"

    exit 1
}