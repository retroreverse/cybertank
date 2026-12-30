/* r4relate.h   (c)Copyright Sequiter Software Inc., 1992-1993.  All rights reserved. */

#define relate4filter_record 101
#define relate4do_remove 102
#define relate4skipped 104
#define relate4blank 105
#define relate4skip_rec 106
#define relate4terminate 107
#define relate4exact 108
#define relate4scan 109
#define relate4approx 110
#define relate4sort_skip 120
#define relate4sort_done 121

struct DATA4LIST_ST ;
struct RELATE4_ST ;
struct RELATION4_ST ;

typedef struct
{
   struct DATA4LIST_ST *data_list ;
   TAG4 *tag ;  /* The tag whose expression could replace the sub-expression */
} E4INFO_REPORT ;

typedef struct
{
   EXPR4 *expr ;
   E4INFO_REPORT *info_report ;  /* One per E4INFO entry */
   struct RELATION4_ST *relation ;
   CODE4 *code_base ;
} L4LOGICAL ;

typedef struct DATA4LIST_ST
{
    struct RELATE4_ST **pointers ;
    unsigned mem_allocated ;
    int pointers_tot ;
    int pointers_used ;
} DATA4LIST ;

typedef struct RELATE4_ST
{
   LINK4 link ;

   EXPR4 *master_expr ;    /* master expression */
   int     match_len ;      /* Number of characters to match */
   TAG4  *data_tag ;      /* Null means record # lookup */
   int     relation_type, sort_type ;  /* relate4exact, relate4scan, relate4approx */
                            /* Top data file is considered to be a Scan */
   int     error_action ;   /* relate4blank, relate4skip_rec, relate4terminate */
   char   *scan_value ;     /* Allocated Memory */
   int     scan_value_len ;

   int is_read ; /*  0 - Neither this data file nor its slaves read */
                 /*  1 - This data file read, slaves unknown */
   DATA4 *data ;   /* This is the master for 'slaves' (if any) and */
                    /* possibly the slave for another data file. */
   struct RELATE4_ST *master ;
   LIST4  slaves ;

   F4FLAG  set ;  /* Specify records for bitmap optimizable sub-expression. */
   struct RELATION4_ST *relation ;
   CODE4 *code_base ;
   char S4PTR *old_record;
} RELATE4 ;

typedef struct
{
   LINK4 link ;
   RELATE4 *ptr ;
} RELATE4LIST ;

typedef struct
{
   LINK4 link ;
   DATA4 *data ;
   RELATE4 *relate ;
} R4DATA_LIST ;

typedef struct RELATION4_ST
{
   RELATE4  relate ;

   LIST4 sort_data_list ;  /* data list for the sort */ 
   LIST4  relate_list ;  /* A list of scan Relate pointers; */
                        /* Includes the top level Relate */
   char *expr_source ;

   char locked ;

   SORT4 sort ;
   char *sort_source ;
   char *other_data, bitmaps_freed, sort_eof_flag, sort_done_flag ;
   int  sort_other_len ;
   long sort_rec_to, sort_rec_on, sort_file_pos, sort_rec_count ;
   FILE4 sorted_file ;
   char sorted_file_name[13] ;

   L4LOGICAL log ;
   int is_initialized ;
   char in_sort ;       /* are we skipping for sorting purposes? */
   char skip_backwards ;   /* is backwards skipping enabled? */

   MEM4 S4PTR *relate_memory ;
   MEM4 S4PTR *relate_list_memory ;
   MEM4 S4PTR *data_list_memory ;
} RELATION4 ;

#ifdef __cplusplus
   extern "C" {
#endif

/* functions used to build the sort data list */
int   S4FUNCTION r4data_list_add( LIST4 *, DATA4 *, RELATE4 * ) ;
int   S4FUNCTION r4data_list_find( LIST4 *, RELATE4 * ) ;
void  S4FUNCTION r4data_list_free( LIST4 * ) ;
int   S4FUNCTION r4data_list_build( LIST4 *, RELATE4 *, EXPR4 *, int ) ;

int   S4FUNCTION e4is_constant( E4INFO * ) ;
int   S4FUNCTION e4is_tag( E4INFO_REPORT *, EXPR4 *, E4INFO *, DATA4 * ) ;

int   S4FUNCTION log4add_to_list( L4LOGICAL *, E4INFO *, DATA4LIST * ) ;
int   S4FUNCTION log4build_database_lists( L4LOGICAL * ) ;
int   S4FUNCTION log4true( L4LOGICAL * ) ;
int   S4FUNCTION log4bitmap_do( L4LOGICAL * ) ; /* Do everything regarding bitmaps */
int   S4FUNCTION log4bitmap_can( L4LOGICAL *, int, DATA4 * ) ;
int   S4FUNCTION log4bitmap_and_or( L4LOGICAL *, int, F4FLAG * ) ; /* Recursive */
int   S4FUNCTION log4bitmap_high_level_and( L4LOGICAL *, int ) ;
int   S4FUNCTION log4bitmap_calc( L4LOGICAL *, int, F4FLAG * ) ;
int   S4FUNCTION log4determine_evaluation_order( L4LOGICAL * ) ;
int   S4FUNCTION log4swap_entries( L4LOGICAL *, int, int ) ;

int   S4FUNCTION data_list4add( DATA4LIST *, CODE4 *, RELATE4 * ) ;
int   S4FUNCTION data_list4expand_from_db_tree( DATA4LIST *, CODE4 * ) ;
int   S4FUNCTION data_list4is_in( DATA4LIST *, RELATE4 * ) ;
int   S4FUNCTION data_list4read_records( DATA4LIST * ) ;
void  S4FUNCTION data_list4remove( DATA4LIST *, DATA4LIST * ) ;

void  S4FUNCTION relate4init_relate( RELATE4 *, RELATION4 *, DATA4 *, CODE4 * ) ;
int   S4FUNCTION relate4blank_set( RELATE4 *, char ) ;       /* Recursive Blank */
int   S4FUNCTION relate4build_scan_list( RELATE4 *, RELATION4 * ) ;
RELATE4 S4PTR * S4FUNCTION relate4create_slave( RELATE4 *, DATA4 *,
                               char *, TAG4 * ) ;
int   S4FUNCTION relate4free_relate( RELATE4 *, int ) ;
void  S4FUNCTION relate4changed( RELATE4 * ) ;  /* Slave has been added or freed */
RELATE4 S4PTR * S4FUNCTION relate4lookup_relate( RELATE4 *, DATA4 * ) ;
int   S4FUNCTION relate4lookup( RELATE4 *, char ) ;  /* Lookup the record */
int   S4FUNCTION relate4match_len( RELATE4 *, int ) ;
int   S4FUNCTION relate4next_record_in_scan( RELATE4 * ) ;
int   S4FUNCTION relate4prev_record_in_scan( RELATE4 * ) ;
int   S4FUNCTION relate4read_in( RELATE4 * ) ;   /* Read a record for this specific data file. */
                            /* Assume Master has already been read ! */
int   S4FUNCTION relate4read_rest( RELATE4 *, char ) ;
void  S4FUNCTION relate4set_not_read( RELATE4 * ) ;
int   S4FUNCTION relate4sort( RELATE4 * ) ;
int   S4FUNCTION relate4lock( RELATE4 * ) ;
int   S4FUNCTION relate4unlock( RELATE4 * ) ;

int   S4FUNCTION relate4error_action( RELATE4 *, int ) ;  /* Set the error action */
int   S4FUNCTION relate4type( RELATE4 *, int ) ;          /* Set the relate type */

int   S4FUNCTION relate4do( RELATE4 * ) ;
int   S4FUNCTION relate4do_one( RELATE4 * ) ;
int   S4FUNCTION relate4skip_enable( RELATE4 S4PTR *, int ) ;

int   S4FUNCTION relate4dbf_in_relation( RELATE4 S4PTR *, DATA4 S4PTR * ) ;


/* RELATION4 functions */
RELATE4 S4PTR * S4FUNCTION relate4init( DATA4 * ) ;
int   S4FUNCTION relate4free( RELATE4 *, int ) ;
void  S4FUNCTION relate4free_bitmaps( RELATE4 * ) ;
int   S4FUNCTION relate4next_scan_record( RELATION4 * ) ;
int   S4FUNCTION relate4prev_scan_record( RELATION4 * ) ;
int   S4FUNCTION relate4skip( RELATE4 *, long ) ;        /* Extended record skip */
int   S4FUNCTION relate4bottom( RELATE4 * ) ;
int   S4FUNCTION relate4top( RELATE4 * ) ;
int   S4FUNCTION relate4query_set( RELATE4 *, char * ) ;
int   S4FUNCTION relate4eof( RELATE4 * ) ;
int   S4FUNCTION relate4sort_set( RELATE4 *, char * ) ;
void  S4FUNCTION relate4sort_free( RELATION4 *, int ) ;
int   S4FUNCTION relate4sort_next_record( RELATION4 * ) ;
int   S4FUNCTION relate4sort_prev_record( RELATION4 * ) ;
int   S4FUNCTION relate4sort_get_record( RELATION4 *, long ) ;

/* Used in designer, 1 Moved Down, 0 No Move, -X Moved Up X, 2 Done */
int S4FUNCTION relate4next( RELATE4 ** ) ;

#ifdef __cplusplus
   }
#endif
