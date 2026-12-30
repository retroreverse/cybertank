/* i4info.c   (c)Copyright Sequiter Software Inc., 1990-1993.  All rights reserved. */

#include "d4all.h"
#ifndef S4UNIX
   #ifdef __TURBOC__
      #pragma hdrstop
   #endif
#endif

TAG4INFO *S4FUNCTION i4tag_info( INDEX4 *index )
{
   TAG4INFO *tag_info ;
   TAG4 *tag_on ;
   int num_tags, i ;

   #ifdef S4DEBUG
      if ( index == 0 )
         e4severe( e4parm, "i4tag_info()" ) ;
   #endif

   if ( index->code_base->error_code < 0 )
      return 0 ;

   num_tags = 0 ;
   for( tag_on = 0 ;; )
   {
      tag_on = (TAG4 *)l4next( &index->tags, tag_on ) ;
      if ( tag_on == 0 )
         break ;
      num_tags++ ;
   }

   if ( index->code_base->error_code < 0 )
      return 0 ;
   tag_info = (TAG4INFO *)u4alloc_free( index->code_base, ( num_tags + 1 ) * sizeof( TAG4INFO ) ) ;
   if ( tag_info == 0 )
      return 0 ;

   for( tag_on = 0, i = 0 ;; i++ )
   {
      tag_on = (TAG4 *)l4next( &index->tags, tag_on ) ;
      if ( tag_on == 0 )
         return ( tag_info ) ;
      tag_info[i].name = tag_on->alias ;
      tag_info[i].expression = tag_on->expr->source ;
      tag_info[i].filter = 0 ;
      #ifndef N4OTHER
         if ( tag_on->filter != 0 )
            tag_info[i].filter = tag_on->filter->source ;
      #endif
      #ifdef S4FOX
         if ( tag_on->header.type_code & 0x01 )
            tag_info[i].unique = tag_on->unique_error ;
      #else
         if ( tag_on->header.unique )
            tag_info[i].unique = tag_on->unique_error ;
      #endif
      #ifdef N4OTHER
         tag_info[i].descending = 0 ;
      #endif
      #ifdef S4FOX
         if ( tag_on->header.descending )
            tag_info[i].descending = r4descending ;
      #endif
      #ifdef S4MDX
         if ( tag_on->header.type_code & 8 )
            tag_info[i].descending = r4descending ;
      #endif
   }
}
