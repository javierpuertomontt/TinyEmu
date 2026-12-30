; TinyEmu Windows x64 per-user installer. Payload is the exact tested portable ZIP.
; Compiled with Inno Setup 6.3+; no downloads, bundled extras or elevated privileges.
#ifndef PayloadDir
  #error PayloadDir must point to the unpacked TinyEmu-windows directory
#endif
#ifndef AppVersion
  #error AppVersion must match the packaged version
#endif
#define AppExe "TinyEmu-v" + AppVersion + ".exe"

[Setup]
AppId={{592707C2-4F3E-462F-A4A3-C30A7BFFB7BD}
AppName=TinyEmu
AppVersion={#AppVersion}
AppPublisher=TinyEmu
AppPublisherURL=https://github.com/javierpuertomontt/TinyEmu
DefaultDirName={localappdata}\Programs\TinyEmu
DefaultGroupName=TinyEmu
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
ArchitecturesAllowed=x64os
ArchitecturesInstallIn64BitMode=x64os
MinVersion=10.0.17763
OutputBaseFilename=TinyEmu-v{#AppVersion}-Setup-Windows-x64
SetupIconFile=..\host\win\tinydroid.ico
UninstallDisplayIcon={app}\{#AppExe}
LicenseFile={#PayloadDir}\LICENSE.txt
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
CloseApplications=yes
RestartApplications=no

[Languages]
Name: "spanish"; MessagesFile: "compiler:Languages\Spanish.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
Source: "{#PayloadDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{userprograms}\TinyEmu"; Filename: "{app}\{#AppExe}"; WorkingDir: "{app}"
Name: "{userdesktop}\TinyEmu"; Filename: "{app}\{#AppExe}"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#AppExe}"; Description: "{cm:LaunchProgram,TinyEmu}"; WorkingDir: "{app}"; Flags: nowait postinstall skipifsilent
