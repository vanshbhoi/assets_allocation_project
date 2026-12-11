$ErrorActionPreference = "Stop"

$compiler = Get-Command g++ -ErrorAction Stop
& $compiler.Source "-std=c++17" "-Wall" "-Wextra" "-pedantic" "main.cpp" "-o" "asset_register.exe"

$inputFile = ".input-test.txt"
"3`nAST-1001`n101`n6`n4`nAST-1001`n6`n7`n" | Set-Content $inputFile
Get-Content -Raw $inputFile | & ".\asset_register.exe"
Remove-Item $inputFile

if (Test-Path "assets.txt") {
    $records = Get-Content "assets.txt"
    if ($records -notcontains "ALLOCATION|AST-1001|101|Aarav Sharma") {
        throw "Allocation record was not written."
    }
    if ($records -notcontains "RETURN|AST-1001") {
        throw "Return record was not written."
    }
}
