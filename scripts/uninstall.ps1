param(
    [string]$InstallDir = "$env:LOCALAPPDATA\Programs\Ldrago",
    [switch]$KeepFiles
)

$ErrorActionPreference = "Stop"

$installPath = [System.IO.Path]::GetFullPath($InstallDir)
$userPath = [Environment]::GetEnvironmentVariable("Path", "User")

if (![string]::IsNullOrWhiteSpace($userPath)) {
    $kept = New-Object System.Collections.Generic.List[string]
    foreach ($part in ($userPath -split ";")) {
        if ([string]::IsNullOrWhiteSpace($part)) { continue }
        $full = $null
        try { $full = [System.IO.Path]::GetFullPath($part.Trim()) } catch { $full = $part.Trim() }
        if (![string]::Equals($full, $installPath, [System.StringComparison]::OrdinalIgnoreCase)) {
            $kept.Add($part.Trim())
        }
    }
    [Environment]::SetEnvironmentVariable("Path", ($kept -join ";"), "User")
}

if (!$KeepFiles -and (Test-Path -LiteralPath $installPath)) {
    Remove-Item -LiteralPath $installPath -Recurse -Force
}

$desktop = [Environment]::GetFolderPath("DesktopDirectory")
$shortcutPath = Join-Path $desktop "Ldrago.lnk"
if (Test-Path -LiteralPath $shortcutPath) {
    Remove-Item -LiteralPath $shortcutPath -Force
}

Write-Host "Removed Ldrago from the user PATH."
if ($KeepFiles) {
    Write-Host "Kept files at: $installPath"
} else {
    Write-Host "Removed install directory: $installPath"
}
Write-Host "Open a new terminal for PATH changes to take effect."
