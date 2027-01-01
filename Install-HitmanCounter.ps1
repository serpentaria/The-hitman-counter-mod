[CmdletBinding()]
param(
	[string]$GamePath
)

$ErrorActionPreference = 'Stop'

function Get-SteamLibraryPaths {
	$steamPaths = [System.Collections.Generic.List[string]]::new()
	$registryPaths = @(
		'HKCU:\Software\Valve\Steam',
		'HKLM:\SOFTWARE\WOW6432Node\Valve\Steam',
		'HKLM:\SOFTWARE\Valve\Steam'
	)

	foreach ($registryPath in $registryPaths) {
		if (Test-Path -LiteralPath $registryPath) {
			$steam = Get-ItemProperty -LiteralPath $registryPath
			foreach ($propertyName in @('SteamPath', 'InstallPath')) {
				$value = $steam.$propertyName
				if ($value -and (Test-Path -LiteralPath $value)) {
					$steamPaths.Add((Resolve-Path -LiteralPath $value).Path)
				}
			}
		}
	}

	foreach ($steamPath in @($steamPaths | Select-Object -Unique)) {
		$steamApps = Join-Path $steamPath 'steamapps'
		$libraryFile = Join-Path $steamApps 'libraryfolders.vdf'
		if (Test-Path -LiteralPath $libraryFile) {
			$matches = Select-String -LiteralPath $libraryFile -Pattern '"path"\s+"([^"]+)"'
			foreach ($match in $matches) {
				$libraryPath = $match.Matches[0].Groups[1].Value.Replace('\\', '\')
				if (Test-Path -LiteralPath $libraryPath) {
					$steamPaths.Add($libraryPath)
				}
			}
		}
	}

	foreach ($steamPath in @($steamPaths | Select-Object -Unique)) {
		$candidate = Join-Path $steamPath 'steamapps\common\HITMAN 3'
		if (Test-Path -LiteralPath (Join-Path $candidate 'Retail\HITMAN3.exe')) {
			return $candidate
		}
	}

	return $null
}

function Get-GameRetailPath {
	param([string]$SelectedPath)

	if (-not $SelectedPath) {
		$SelectedPath = Get-SteamLibraryPaths
	}

	if (-not $SelectedPath) {
		Add-Type -AssemblyName System.Windows.Forms
		$dialog = [System.Windows.Forms.FolderBrowserDialog]::new()
		$dialog.Description = 'Select the HITMAN 3 Retail folder (the folder containing HITMAN3.exe).'
		$dialog.ShowNewFolderButton = $false
		if ($dialog.ShowDialog() -ne [System.Windows.Forms.DialogResult]::OK) {
			throw 'Installation cancelled: no game folder was selected.'
		}
		$SelectedPath = $dialog.SelectedPath
	}

	$SelectedPath = (Resolve-Path -LiteralPath $SelectedPath).Path
	if ((Split-Path -Leaf $SelectedPath) -ieq 'Retail') {
		$retailPath = $SelectedPath
	}
	else {
		$retailPath = Join-Path $SelectedPath 'Retail'
	}

	if (-not (Test-Path -LiteralPath (Join-Path $retailPath 'HITMAN3.exe'))) {
		throw "Could not find HITMAN3.exe in '$retailPath'. Pass the game root or Retail folder with -GamePath."
	}

	return $retailPath
}

$payloadPath = Join-Path $PSScriptRoot 'Retail'
if (-not (Test-Path -LiteralPath $payloadPath)) {
	throw 'The Retail payload is missing. Extract the complete HitmanCounter release ZIP before running this installer.'
}

$retailPath = Get-GameRetailPath -SelectedPath $GamePath

Write-Host ''
Write-Host 'Hitman Counter installer' -ForegroundColor Cyan
Write-Host "Game folder: $retailPath"
Write-Host 'The ZHM Mod SDK loader and HitmanCounter will be installed or updated.'
Write-Host 'This package does not include the SDK sample mods. Existing unrelated game files and mods are left untouched.'
Write-Host ''
$confirmation = Read-Host 'Continue? [Y/N]'
if ($confirmation -notin @('Y', 'y', 'Yes', 'yes')) {
	Write-Host 'Installation cancelled.'
	exit 0
}

try {
	Copy-Item -Path (Join-Path $payloadPath '*') -Destination $retailPath -Recurse -Force
}
catch [System.UnauthorizedAccessException] {
	throw "Access denied while writing to '$retailPath'. Run PowerShell as Administrator and start this installer again. Details: $($_.Exception.Message)"
}
catch {
	throw "Installation failed while copying files to '$retailPath'. Details: $($_.Exception.Message)"
}

Write-Host ''
Write-Host 'Installation completed. Launch the game, enable HitmanCounter in the ZHM Mod SDK mod selection, load a mission, and press F4.' -ForegroundColor Green
