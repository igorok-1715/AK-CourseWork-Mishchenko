Set-Location $PSScriptRoot

$assembler = "..\x64\Debug\Assembler.exe"
$simulator = "..\x64\Debug\Simulator.exe"

if (!(Test-Path $assembler) -or !(Test-Path $simulator)) {
    Write-Host "Build both projects first!" -ForegroundColor Red
    exit 1
}

$template = Get-Content "multiply.asm" -Raw

$tests = @(
    @{A=123; B=45}
    @{A=0; B=25}
    @{A=25; B=0}
    @{A=1; B=32767}
    @{A=255; B=255}
    @{A=32767; B=2}
    @{A=100; B=100}
    @{A=32767; B=32767}
)

New-Item -ItemType Directory -Path "MultiplyTests" -Force | Out-Null
New-Item -ItemType Directory -Path "MultiplyResults" -Force | Out-Null

$passed = 0
$failed = 0
$summary = @()

Write-Host "================================================"
Write-Host "       COMPUTER ARCHITECTURE - VARIANT 15"
Write-Host "          Mishchenko I. V. KI-303"
Write-Host "             MULTIPLICATION TESTING"
Write-Host "================================================"

for ($i = 0; $i -lt $tests.Count; $i++) {

    $a = $tests[$i].A
    $b = $tests[$i].B

    $name = "multiply{0:D2}" -f ($i + 1)

    $asm = "MultiplyTests\$name.asm"
    $mc = "MultiplyTests\$name.mc"

    $expected = ($a * $b) % 65536

    $code = $template -replace '(?m)^mcand\s+\.fill\s+-?\d+', "mcand .fill $a"
    $code = $code -replace '(?m)^mplier\s+\.fill\s+-?\d+', "mplier .fill $b"

    Set-Content -Path $asm -Value $code -Encoding ASCII

    $assembly = & $assembler $asm $mc 2>&1
    $assemblyExit = $LASTEXITCODE

    $assembly | Out-File "MultiplyResults\$name-assembler.txt"

    if ($assemblyExit -ne 0) {
        $message = "$name : ASSEMBLY FAILED"
        Write-Host $message -ForegroundColor Red
        $summary += $message
        $failed++
        continue
    }

    $simulation = & $simulator $mc 2>&1
    $simulationExit = $LASTEXITCODE

    $simulation | Out-File "MultiplyResults\$name-simulator.txt"

    $output = $simulation -join "`n"

    $registers = [regex]::Matches(
        $output,
        '(?m)^\s*R0:\s*(\d+)'
    )

    $count = [regex]::Match(
        $output,
        'Total instructions executed:\s*(\d+)'
    )

    if ($simulationExit -ne 0 -or
        $registers.Count -eq 0 -or
        !$count.Success -or
        $output -notmatch "SIMULATION COMPLETED SUCCESSFULLY") {

        $message = "$name : SIMULATION FAILED"
        Write-Host $message -ForegroundColor Red
        $summary += $message
        $failed++
        continue
    }

    $actual = [int]$registers[$registers.Count - 1].Groups[1].Value
    $instructions = [int]$count.Groups[1].Value

    if ($actual -eq $expected -and $instructions -le 1000) {

        $message = "$name : PASSED | $a * $b = $actual | Instructions: $instructions"

        Write-Host $message -ForegroundColor Green

        $summary += $message
        $passed++
    }
    else {

        $message = "$name : FAILED | Expected: $expected | Actual: $actual | Instructions: $instructions"

        Write-Host $message -ForegroundColor Red

        $summary += $message
        $failed++
    }
}

Write-Host "================================================"
Write-Host "Total multiplication tests: $($tests.Count)"
Write-Host "Passed: $passed" -ForegroundColor Green
Write-Host "Failed: $failed" -ForegroundColor Red
Write-Host "================================================"

$summary += "Total multiplication tests: $($tests.Count)"
$summary += "Passed: $passed"
$summary += "Failed: $failed"

if ($failed -eq 0) {
    Write-Host "FINAL RESULT: ALL MULTIPLICATION TESTS PASSED" -ForegroundColor Green
    $summary += "FINAL RESULT: ALL MULTIPLICATION TESTS PASSED"
}
else {
    Write-Host "FINAL RESULT: SOME TESTS FAILED" -ForegroundColor Red
    $summary += "FINAL RESULT: SOME TESTS FAILED"
}

$summary | Out-File "MultiplyResults\Summary.txt"

if ($failed -gt 0) {
    exit 1
}

exit 0