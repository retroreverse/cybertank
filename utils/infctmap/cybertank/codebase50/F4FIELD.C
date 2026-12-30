/* f4field.c (c)Copyright Sequiter Software Inc., 1990-1993.  All rights reserved. */

#include "d4all.h"
#ifndef S4UNIX
   #ifdef __TURBOC__
      #pragma hdrstop
   #endif
#endif

char *S4FUNCTION f4assign_ptr( FIELD4 *field )
{
   #ifdef S4DEBUG
      if ( field == 0 )
         e4severe( e4parm, "f4assign_ptr()" ) ;
   #endif

   field->data->record_changed = 1 ;
   return ( field->data->record + field->offset ) ;
}

void S4FUNCTION f4blank( FIELD4 *field )
{
   #ifdef S4VBASIC
      if ( c4parm_check( field, 3, "f4blank():" ) )
         return ;
   #endif

   #ifdef S4DEBUG
      if ( field == 0 )
         e4severe( e4parm, "f4blank()" ) ;
   #endif

   memset( f4assign_ptr( field ), ' ', field->len ) ;
}

DATA4 *S4FUNCTION f4data( FIELD4 *field )
{
   #ifdef S4DEBUG
      if ( field == 0 )
         e4severe( e4parm, "f4data()" ) ;
   #endif

   return field->data ;
}

int S4FUNCTION f4decimals( FIELD4 *field )
{
   #ifdef S4VBASIC
      if ( c4parm_check( field, 3, "f4decimals():" ) )
         return -1 ;
   #endif

   #ifdef S4DEBUG
      if ( field == 0 )
         e4severe( e4parm, "f4decimals()" ) ;
   #endif

   return field->dec ;
}

unsigned S4FUNCTION f4len( FIELD4 *field )
{
   #ifdef S4VBASIC
      if ( c4parm_check( field, 3, "f4len():" ) )
         return -1 ;
   #endif

   #ifdef S4DEBUG
      if ( field == 0 )
         e4severe( e4parm, "f4len()" ) ;
   #endif

   return field->len ;
}

char *S4FUNCTION f4name( FIELD4 *field )
{
   #ifdef S4VBASIC
      if ( c4parm_check( field, 3, "f4name():" ) )
         return 0 ;
   #endif

   #ifdef S4DEBUG
      if ( field == 0 )
         e4severe( e4parm, "f4name()" ) ;
   #endif

   return field->name ;
}

int  S4FUNCTION f4type( FIELD4 *field )
{
   #ifdef S4VBASIC
      if ( c4parm_check( field, 3, "f4type():" ) )
         return -1 ;
   #endif

   #ifdef S4DEBUG
      if ( field == 0 )
         e4severe( e4parm, "f4type()" ) ;
   #endif

   if ( field->type == 'F' )
      return (int)r4num ;
   else
      return (int)field->type ;
}
