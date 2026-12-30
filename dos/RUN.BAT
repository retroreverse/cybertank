@echo off
b:\bin\bcc @PAD.CFG PAD.C > PAD.LOG
b:\bin\bcc @G02.CFG G02.C > G02.LOG
b:\bin\bcc @G02.CFG D09.C > D09.LOG
b:\bin\bcc @G03.CFG G03.C > G03.LOG
b:\bin\bcc @G03.CFG D10.C > D10.LOG
b:\bin\bcc @G04.CFG G04.C > G04.LOG
b:\bin\bcc @G04.CFG D11.C > D11.LOG
b:\bin\bcc @G05.CFG G05.C > G05.LOG
b:\bin\bcc @G05.CFG D12.C > D12.LOG
b:\bin\bcc @G06.CFG G06.C > G06.LOG
b:\bin\bcc @G06.CFG D13.C > D13.LOG
b:\bin\bcc @G07.CFG G07.C > G07.LOG
b:\bin\bcc @G07.CFG D14.C > D14.LOG
b:\bin\bcc @G08.CFG G08.C > G08.LOG
b:\bin\bcc @G08.CFG D23.C > D23.LOG
b:\bin\implib GALIMP.LIB MAJORBBS.DEF > GALIMP.LOG
b:\bin\implib GSBLIMP.LIB GALGSBL.DEF > GSBLIMP.LOG
if exist INFREG.LIB del INFREG.LIB
b:\bin\tlib INFREG.LIB +G08 +D23 > TLIB.LOG
b:\bin\tlink @BUILD.LNK > LINK.LOG
if errorlevel 1 goto failed
echo 0 > LINK.RC
goto done
:failed
echo 1 > LINK.RC
:done
exit
