// FreeType 2.9.1 (src/pshinter/pshglob.c): psh_blues_set_zones.

typedef unsigned char FT_Bool;
typedef signed short FT_Short;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Fixed;

typedef struct PSH_Blue_ZoneRec_
{
  FT_Int org_ref;     /* 0x00 */
  FT_Int org_delta;   /* 0x04 */
  FT_Int org_top;     /* 0x08 */
  FT_Int org_bottom;  /* 0x0C */
  FT_Int cur_ref;     /* 0x10 */
  FT_Int cur_delta;   /* 0x14 */
  FT_Int cur_bottom;  /* 0x18 */
  FT_Int cur_top;     /* 0x1C */
} PSH_Blue_ZoneRec, *PSH_Blue_Zone;

typedef struct PSH_Blue_TableRec_
{
  FT_UInt count;              /* 0x000 */
  PSH_Blue_ZoneRec zones[16]; /* 0x004 */
} PSH_Blue_TableRec, *PSH_Blue_Table;

typedef struct PSH_BluesRec_
{
  PSH_Blue_TableRec normal_top;     /* 0x000 */
  PSH_Blue_TableRec normal_bottom;  /* 0x204 */
  PSH_Blue_TableRec family_top;     /* 0x408 */
  PSH_Blue_TableRec family_bottom;  /* 0x60C */
  FT_Fixed blue_scale;              /* 0x810 */
  FT_Int blue_shift;                /* 0x814 */
  FT_Int blue_threshold;            /* 0x818 */
  FT_Int blue_fuzz;                 /* 0x81C */
  FT_Bool no_overshoots;            /* 0x820 */
} PSH_BluesRec, *PSH_Blues;

void sub_0000000140A01810(PSH_Blues target, FT_Bool is_others, FT_UInt read_count, FT_Short* read, PSH_Blue_Table top_table, PSH_Blue_Table bot_table);   // 0x0000000140A01810

/* Set a blues table from the input, then sanitize and expand it with the blue fuzz. */
// 0x0000000140A01950
void sub_0000000140A01950(PSH_Blues target, FT_UInt count, FT_Short* blues, FT_UInt count_others, FT_Short* other_blues, FT_Int fuzz, FT_Int family)
{
  PSH_Blue_Table  top_table, bot_table;
  FT_UInt         count_top, count_bot;


  if ( family )
  {
    top_table = &target->family_top;
    bot_table = &target->family_bottom;
  }
  else
  {
    top_table = &target->normal_top;
    bot_table = &target->normal_bottom;
  }

  /* read the input blue zones, and build two sorted tables  */
  /* (one for the top zones, the other for the bottom zones) */
  top_table->count = 0;
  bot_table->count = 0;

  /* first, the blues */
  /* non-original: target is passed as nullptr because psh_blues_set_zones_0 never reads it and LTCG dropped it */
  sub_0000000140A01810( nullptr, 0,
                        count, blues, top_table, bot_table );
  sub_0000000140A01810( nullptr, 1,
                        count_others, other_blues, top_table, bot_table );

  count_top = top_table->count;
  count_bot = bot_table->count;

  /* sanitize top table */
  if ( count_top > 0 )
  {
    PSH_Blue_Zone  zone = top_table->zones;


    for ( count = count_top; count > 0; count--, zone++ )
    {
      FT_Int  delta;


      if ( count > 1 )
      {
        delta = zone[1].org_ref - zone[0].org_ref;
        if ( zone->org_delta > delta )
          zone->org_delta = delta;
      }

      zone->org_bottom = zone->org_ref;
      zone->org_top    = zone->org_delta + zone->org_ref;
    }
  }

  /* sanitize bottom table */
  if ( count_bot > 0 )
  {
    PSH_Blue_Zone  zone = bot_table->zones;


    for ( count = count_bot; count > 0; count--, zone++ )
    {
      FT_Int  delta;


      if ( count > 1 )
      {
        delta = zone[0].org_ref - zone[1].org_ref;
        if ( zone->org_delta < delta )
          zone->org_delta = delta;
      }

      zone->org_top    = zone->org_ref;
      zone->org_bottom = zone->org_delta + zone->org_ref;
    }
  }

  /* expand top and bottom tables with blue fuzz */
  {
    FT_Int         dim, top, bot, delta;
    PSH_Blue_Zone  zone;


    zone  = top_table->zones;
    count = count_top;

    for ( dim = 1; dim >= 0; dim-- )
    {
      if ( count > 0 )
      {
        /* expand the bottom of the lowest zone normally */
        zone->org_bottom -= fuzz;

        /* expand the top and bottom of intermediate zones;    */
        /* checking that the interval is smaller than the fuzz */
        top = zone->org_top;

        for ( count--; count > 0; count-- )
        {
          bot   = zone[1].org_bottom;
          delta = bot - top;

          if ( delta / 2 < fuzz )
            zone[0].org_top = zone[1].org_bottom = top + delta / 2;
          else
          {
            zone[0].org_top    = top + fuzz;
            zone[1].org_bottom = bot - fuzz;
          }

          zone++;
          top = zone->org_top;
        }

        /* expand the top of the highest zone normally */
        zone->org_top = top + fuzz;
      }
      zone  = bot_table->zones;
      count = count_bot;
    }
  }
}
