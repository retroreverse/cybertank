ECHO OFF
ECHO :  This File Rebuilds the Borland C++ Screen I/O Library W4.LIB
ECHO :  During this process files 'W4.LIB' and 'OUT' are erased.
ECHO :
ECHO :
ECHO :  Warning:  Please read the '42UPGRAD.DOC' file for installing
ECHO :            procedures prior to running this batch file.
ECHO :  
ECHO :  Press Ctrl C or Break to abort.
ECHO :
PAUSE
ECHO ON
erase out
erase w4.lib
bcc %1 %2 %3 %4 -DTURBO -c -ml -G -O -Z C4_F.C G4.C G4CHAR.C G4MENU.C >out
bcc %1 %2 %3 %4 -DTURBO -c -ml -G -O -Z H4.C H4FIRST.C H4MOVE.C >> out
bcc %1 %2 %3 %4 -DTURBO -c -ml -G -O -Z N4.C N4MESSAG.C P4MISC.C >>out
bcc %1 %2 %3 %4 -DTURBO -c -ml -G -O -Z U4ERROR.C U4FILE.C U4NAME_F.C >>out
bcc %1 %2 %3 %4 -DTURBO -c -ml -G -O -Z W4.C W4INIT_U.C U4UPGRAD.C G4FIELD2.C >>out
tlib w4.lib /C +C4_F.OBJ +G4.OBJ +G4CHAR.OBJ +G4MENU.OBJ >>out
tlib w4.lib /C +H4.OBJ +H4FIRST.OBJ +H4MOVE.OBJ +G4FIELD2.OBJ >>out
tlib w4.lib /C +N4.OBJ +N4MESSAG.OBJ +P4MISC.OBJ >>out
tlib w4.lib /C +U4ERROR.OBJ +U4FILE.OBJ +U4NAME_F.OBJ >>out
tlib w4.lib /C +W4.OBJ +W4INIT_U.OBJ +W4ASM.OBJ +U4UPGRAD.OBJ >>out

