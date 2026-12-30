/* d4all.h   (c)Copyright Sequiter Software Inc., 1991-1993. All rights reserved. */

/**********************************************************************/
/**********            USER SWITCH SETTINGS AREA            ***********/

/* Index File compatibility options */
   #define S4FOX    1  
/* #define S4CLIPPER 2 */
/* #define S4MDX     4 */
/* #define S4NDX     8 */

/* Specify Operating Environment or Screen Output Option - Default is DOS */
/* #define S4DLL      16 */
/* #define S4WINDOWS  32 */
/* #define S4OS2      64 */
/* #define S4CODE_SCREENS 128 */

/* General Configuration Options */
   #define S4DEBUG
   #define S4ERROR_HOOK
/* #define S4LOCK_CHECK   */
/* #define S4LOCK_HOOK    */
/* #define S4MAX          */
/* #define S4MEMO_OFF     */
/* #define S4OLD_CODE     */
/* #define S4OPTIMIZE_OFF */
/* #define S4PORTABLE     */
/* #define S4SAFE         */
   #define S4SINGLE
/**********************************************************************/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#ifdef S4UNIX
   #include "p4port.h"
   #include <prototypes.h>
#else
   #include <limits.h>
   #include <io.h>
   #include <stdarg.h>
#endif

#include "d4data.h"
#include "f4flag.h"
#include "e4expr.h"
#include "s4sort.h"
#include "e4error.h"

#include "o4opt.h"
#include "r4relate.h"

#ifdef S4WINDOWS
   #include <windows.h>
#endif

#include "r4report.h"

#define S4OPT_DETECT
#define S4VERSION  5001
