[Version]
Class=IEXPRESS
SEDVersion=3

[Options]
PackagePurpose=InstallApp
ShowInstallProgramWindow=1
HideExtractAnimation=0
UseLongFileName=1
InsideCompressed=1
CAB_FixedSize=0
CAB_ResvCodeSigning=0
RebootMode=N
InstallPrompt=%InstallPrompt%
DisplayLicense=%DisplayLicense%
FinishMessage=%FinishMessage%
TargetName=%TargetName%
FriendlyName=%FriendlyName%
AppLaunched=%AppLaunched%
PostInstallCmd=<None>
AdminQuietInstCmd=install.cmd
UserQuietInstCmd=install.cmd
SourceFiles=SourceFiles

[SourceFiles]
SourceFiles0=%SourceFiles0%

[SourceFiles0]
ggml.dll=
ggml-base.dll=
ggml-cpu.dll=
install.cmd=
LdragoGUI.exe=
license.txt=
llama.dll=
my_agent.exe=


[Strings]
FinishMessage=Ldrago installed successfully.
InstallPrompt=This setup will install Ldrago for the current Windows user.
DisplayLicense=license.txt
TargetName=D:\agent-0\quantum\agentic\Ldrago\dist\LdragoSetup-test.exe
FriendlyName=Ldrago Setup
AppLaunched=install.cmd
SourceFiles0=D:\agent-0\quantum\agentic\Ldrago\dist\setup-stage
