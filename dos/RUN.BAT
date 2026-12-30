@echo off
path b:\bin;i:\bin
WGSMSX INFCTMSG.MSG nul INFCTMSG.H > MSX.LOG
b:\bin\bcc @INC.CFG G02.C > G02.LOG
b:\bin\bcc @INC.CFG G03.C > G03.LOG
b:\bin\bcc @INC.CFG G04.C > G04.LOG
b:\bin\bcc @INC.CFG G05.C > G05.LOG
b:\bin\bcc @INC.CFG G06.C > G06.LOG
b:\bin\bcc @INC.CFG G07.C > G07.LOG
b:\bin\bcc @INC.CFG G08.C > G08.LOG
b:\bin\implib WGSERVER.LIB WGSERVER.DEF >> IMPLIB.LOG
b:\bin\implib GALGSBL.LIB GALGSBL.DEF >> IMPLIB.LOG
b:\bin\implib GALME.LIB GALME.DEF >> IMPLIB.LOG
i:\bin\tasm /m2 C0WGDLL.ASM > TASM.LOG
b:\bin\tlink @BUILD.LNK > LINK.LOG
if errorlevel 1 goto failed
echo 0 > LINK.RC
goto done
:failed
echo 1 > LINK.RC
:done
exit
