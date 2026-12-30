"""Names of the functions and data of INFCT.DLL, by address.

FUNCTIONS and DATA give the one name the generated sources use for each address.  Sources of
the names: the module's own text (INFCTMSG.MSG calls option 28 SHOOTDWN, "Percentage for AMS
to destroy incoming missile"), the command table, the names of the shards, and use.
Names of the texts that only tables point at are made from the tables (see table_names).
"""
import re

MAX_NAME = 30        # significant characters of a name, less the leading underscore

FUNCTIONS = {
    2: {  # G02: module entry points, accounts, the nightly run
        0x0000: 'init__infct', 0x061b: 'module_input', 0x0d0f: 'count_user_tanks', 0x0dd6: 'list_user_tanks',
        0x0f60: 'module_logon', 0x1067: 'create_account', 0x1154: 'reset_session', 0x1416: 'module_hangup',
        0x1555: 'module_delete_user', 0x1590: 'module_midnight', 0x1a03: 'update_province', 0x20fc: 'tax_revenue',
        0x2141: 'day_of_week', 0x215e: 'module_shutdown', 0x21b6: 'module_status', 0x22ae: 'read_transfer_block',
        0x2306: 'count_demo_day'},
    3: {  # G03: firing
        0x0000: 'impact_not_a_missile', 0x0014: 'cmd_fire', 0x0090: 'fire_weapon', 0x0473: 'find_target',
        0x0533: 'fire_direct', 0x0a05: 'launch_missile', 0x0d71: 'missile_impact', 0x0f21: 'nuclear_impact',
        0x10fb: 'devastate_zone', 0x11f6: 'launch_antiradar', 0x1394: 'attack_troops', 0x1bd5: 'attack_resources'},
    4: {  # G04: buying and fitting out a tank
        0x0000: 'shop_input', 0x0114: 'shop_start', 0x026b: 'shop_model', 0x0547: 'shop_hull',
        0x0635: 'can_buy_hull', 0x0696: 'install_hull', 0x06fd: 'shop_armor', 0x07eb: 'can_buy_armor',
        0x084c: 'install_armor', 0x08b1: 'shop_chassis', 0x09a4: 'can_buy_chassis', 0x0a73: 'install_chassis',
        0x0ade: 'shop_weapon', 0x0c4c: 'can_buy_weapon', 0x0d11: 'install_weapon', 0x0e06: 'show_weapon_banks',
        0x0e9e: 'shop_system', 0x1031: 'can_buy_system', 0x10b6: 'install_system', 0x1177: 'shop_fire_control',
        0x1267: 'can_buy_fire_control', 0x12c8: 'install_fire_control', 0x12fe: 'shop_tank_name',
        0x1362: 'save_new_tank', 0x14bc: 'create_mechanoid', 0x19ba: 'shop_message', 0x19d9: 'shop_prompt'},
    5: {  # G05: output to other players, distances, damage
        0x0000: 'has_prefix', 0x0034: 'send_to_all', 0x0075: 'send_to_others', 0x00c2: 'send_to_channel',
        0x0107: 'send_to_user', 0x0179: 'send_to_province', 0x020e: 'send_to_others_in_province',
        0x02af: 'find_online_user', 0x0421: 'format_number', 0x0508: 'find_session_by_letter',
        0x05c7: 'count_hunters', 0x062e: 'tank_distance', 0x06a8: 'zone_distance', 0x072e: 'tank_bearing',
        0x07a8: 'zone_bearing', 0x08d2: 'heading_name', 0x0976: 'nearest_heading', 0x09d8: 'count_buildings',
        0x0a1f: 'terrain_cover', 0x0a74: 'in_neutral_zone', 0x0ac4: 'damage_tank', 0x0c0f: 'damage_component',
        0x0e8f: 'destroy_tank', 0x1392: 'victory_text', 0x142f: 'load_province'},
    6: {  # G06: timer routines
        0x0000: 'movement_tick', 0x0125: 'turn_tank', 0x0188: 'change_speed', 0x01e0: 'move_tank',
        0x056b: 'weapons_tick', 0x063f: 'reload_weapons', 0x06ed: 'advance_incoming', 0x095f: 'advance_outgoing',
        0x0b5b: 'repair_tick', 0x0c5a: 'repair_tank', 0x1201: 'run_antimissile', 0x1356: 'run_hologram',
        0x145f: 'count_down_self_destruct', 0x14d0: 'mechanoid_tick', 0x1580: 'run_mechanoid',
        0x1bdd: 'ground_forces_tick', 0x1cd5: 'ground_forces_fire'},
    7: {  # G07: the commands (the names of the command table)
        0x0000: 'find_command', 0x00ff: 'game_input', 0x0218: 'cmd_help', 0x02c6: 'cmd_quit', 0x03c4: 'cmd_top',
        0x04a6: 'cmd_name', 0x0744: 'cmd_give', 0x09a6: 'cmd_bank', 0x0b60: 'bank_borrow', 0x0c89: 'bank_repay',
        0x0d85: 'cmd_report', 0x0eaf: 'list_provinces', 0x0fef: 'cmd_self_destruct', 0x1121: 'cmd_send',
        0x12c2: 'cmd_encrypt', 0x136c: 'cmd_silence', 0x139b: 'cmd_who', 0x1459: 'cmd_velocity',
        0x15ce: 'cmd_heading', 0x1809: 'cmd_jump', 0x18cc: 'cmd_map', 0x1c74: 'cmd_survey', 0x2340: 'rating_text',
        0x239a: 'percent_text', 0x23e5: 'quantity_text', 0x24c5: 'cmd_target', 0x261d: 'target_tank',
        0x278e: 'target_bearing', 0x27ff: 'target_zone', 0x2a83: 'target_troops', 0x2d69: 'target_resources',
        0x3033: 'describe_defenders', 0x31fb: 'cmd_sight', 0x33bb: 'cmd_scan', 0x3784: 'cmd_long_range_scan',
        0x38ae: 'cmd_short_range_scan', 0x399c: 'draw_short_range_scan', 0x3b82: 'cmd_display',
        0x3d8b: 'cmd_fire_control_report', 0x40fd: 'cmd_damage_report', 0x44ac: 'damage_text', 0x4506: 'heat_text',
        0x456f: 'cmd_incoming_report', 0x462a: 'cmd_helm', 0x487f: 'cmd_repair', 0x4a10: 'cmd_load',
        0x4c0f: 'cmd_list', 0x4cac: 'cmd_add', 0x4fa5: 'cmd_drop', 0x508e: 'cmd_build', 0x55b1: 'cmd_remove',
        0x57fb: 'cmd_set', 0x5cad: 'cmd_ecm', 0x5e50: 'cmd_antimissile', 0x5f60: 'cmd_hologram',
        0x60ad: 'cmd_shield', 0x619a: 'cmd_screen', 0x6287: 'cmd_debug', 0x655a: 'debug_tank',
        0x69b1: 'select_province_db', 0x69d0: 'cmd_sysop_set'},
    8: {  # G08: the activation check
        0x0000: 'check_activation', 0x005e: 'decode_activation', 0x00b4: 'find_activation'},
}

# address: name, or (name, declaration with @ for the name).  Without a declaration the text or
# number takes the type its bytes and the code show.
DATA = {
    9: {
        0x0000: ('terrain_types', 'Terrain @[7]'), 0x004d: ('infct_module', 'struct module @'),
        0x008a: ('daily_log_name', 'char @[]'), 0x009e: ('registered', 'int @'), 0x00a0: ('demo_expired', 'int @'),
        0x00a2: ('logon_ad_counter', 'unsigned char @'), 0x00a3: ('activation_code', 'char far *@'),
        0x00a7: ('transfer_block', 'char @[240]'), 0x0197: ('transfer_files', 'FILE *@[256]'),
        0x0597: ('module_number', 'int @'), 0x0599: ('scratch_text2', 'char @[80]'), 0x05e9: ('scratch_text', 'char @[80]'),
        0x0639: ('tank_db', 'struct btvblk far *@'), 0x063d: ('province_db', 'struct btvblk far *@'),
        0x0641: ('account_db', 'struct btvblk far *@'), 0x0645: ('previous_report', 'FILE *@'),
        0x0649: ('daily_log', 'FILE *@'), 0x064d: ('infct_messages', 'FILE *@'),
        0x0651: ('heroes_file_name', 'char far *@'), 0x0655: ('nation_report_name', 'char far *@'),
        # the options, in the order of the message file from the end
        0x0659: ('neutral_zone_col', 'int @'), 0x065b: ('neutral_zone_row', 'int @'), 0x065d: ('neutral_zone_enabled', 'int @'),
        0x065f: ('color_maps', 'int @'), 0x0661: ('minerals_per_nuke', 'int @'), 0x0663: ('antimissile_percent', 'int @'),
        0x0665: ('screen_absorption', 'int @'), 0x0667: ('shield_absorption', 'int @'), 0x0669: ('capital_cost', 'long @'),
        0x066d: ('factory_cost', 'long @'), 0x0671: ('max_factories', 'int @'), 0x0673: ('allow_gang_up', 'int @'),
        0x0675: ('allow_hunting_packs', 'int @'), 0x0677: ('min_kills_hunted', 'int @'), 0x0679: ('hunting_range', 'int @'),
        0x067b: ('mechanoid_count', 'int @'), 0x067d: ('superpower_population', 'long @'), 0x0681: ('top_player_count', 'int @'),
        0x0683: ('max_user_tanks', 'int @'), 0x0685: ('default_debt', 'long @'), 0x0689: ('loan_interest', 'int @'),
        0x068b: ('max_total_loans', 'long @'), 0x068f: ('max_single_loan', 'long @'), 0x0693: ('min_balance_to_give', 'long @'),
        0x0697: ('starting_cash', 'long @'), 0x069b: ('game_credit_rate', 'int @'), 0x069d: ('logon_top_players', 'int @'),
        0x069f: ('logon_ad_frequency', 'int @'), 0x06a1: ('logon_ads', 'int @'),
        0x06a3: ('other_session', 'Session far *@'), 0x06a7: ('current_session', 'Session far *@'),
        0x06ab: ('sessions', 'Session far *@'), 0x06af: ('map_size', 'int @'),
        0x06bb: ('empty_text', 'char @[]'), 0x06c6: ('mode_read_text', 'char @[]'),
        0x070b: ('module_file', 'char @[]'), 0x0715: ('message_file', 'char @[]'), 0x0722: ('account_file', 'char @[]'),
        0x072f: ('province_file', 'char @[]'), 0x073c: ('tank_file', 'char @[]'), 0x0749: ('memory_warning', 'char @[]'),
        0x0759: ('memory_warning_detail', 'char @[]'), 0x076c: ('mode_write_text', 'char @[]'), 0x076f: ('log_open_error', 'char @[]'),
        0x0783: ('transfer_format', 'char @[]'), 0x0786: ('report_title', 'char @[]'), 0x07b8: ('report_date_format', 'char @[]'),
        0x07e3: ('report_rule', 'char @[]'), 0x0816: ('report_military', 'char @[]'), 0x082f: ('module_id', 'char @[]'),
        0x0835: ('demo_record_userid', 'char @[]'), 0x084e: ('demo_warning', 'char @[]'), 0x0867: ('expired_warning', 'char @[]'),
        0x087b: ('module_version', 'char @[]'), 0x087f: ('no_report_text', 'char @[]'), 0x08a1: ('clear_screen_text', 'char @[]'),
        0x08a3: ('no_heroes_file_text', 'char @[]'), 0x08cb: ('exit_word', 'char @[]'), 0x08cd: ('custom_model_text', 'char @[]'),
        0x08d6: ('no_province_text', 'char @[]'), 0x08fa: ('midnight_begin_log', 'char @[]'), 0x090c: ('midnight_reset_log', 'char @[]'),
        0x0922: ('midnight_provinces_log', 'char @[]'), 0x0937: ('report_affairs', 'char @[]'), 0x094b: ('midnight_players_log', 'char @[]'),
        0x0962: ('one_percent', 'double @'), 0x096a: ('report_diplomatic', 'char @[]'), 0x0985: ('superpower_gained_log', 'char @[]'),
        0x09a5: ('superpower_lost_log', 'char @[]'), 0x09cf: ('loan_default_log', 'char @[]'), 0x0a03: ('midnight_end_log', 'char @[]'),
        0x0a13: ('one_million', 'float @'), 0x0a17: ('one_quarter', 'float @'), 0x0a1b: ('five_percent', 'double @'),
        0x0a23: ('starvation_log', 'char @[]'), 0x0a4e: ('unnamed_province', 'char @[]'), 0x0a59: ('fifteen_percent', 'double @'),
        0x0a61: ('unrest_log', 'char @[]'), 0x0a93: ('ten', 'float @'), 0x0a97: ('revolt_log', 'char @[]'),
        0x0ac4: ('revenue_divisor', 'float @'), 0x0ac8: ('demo_reset_log', 'char @[]'), 0x0afd: ('demo_contact_log', 'char @[]'),
        0x0b2a: ('demo_publisher_log', 'char @[]'), 0x0b46: ('demo_vendor_log', 'char @[]')},
    10: {
        0x0000: ('weapon_types', 'WeaponType @[16]'), 0x01e0: ('weapon_type_count', 'int @'), 0x01e2: ('attack_key', 'int @[2]'),
        0x01e6: ('fire_bearing', 'int @'), 0x01e8: ('fire_distance', 'int @'), 0x01ea: ('fire_type', 'int @'), 0x01ec: ('fire_bank', 'int @'),
        0x02a7: ('impact_error', 'char @[]'), 0x02b7: ('nuclear_blast_log', 'char @[]'), 0x02e7: ('coordinates_format', 'char @[]'),
        0x02ed: ('province_name_format', 'char @[]'), 0x02f0: ('capture_log', 'char @[]'), 0x0313: ('factory_destroyed_log', 'char @[]'),
        0x0344: ('grain_text', 'char @[]'), 0x034a: ('oil_text', 'char @[]'), 0x034e: ('minerals_text', 'char @[]')},
    11: {
        0x0000: ('hull_types', 'HullType @[6]'), 0x0078: ('chassis_types', 'ChassisType @[5]'), 0x00b4: ('armor_types', 'ArmorType @[7]'),
        0x0108: ('fire_control_types', 'FireControlType @[5]'), 0x0158: ('system_types', 'SystemType @[5]'),
        0x01b2: ('tank_models', 'TankModel @[14]'),
        0x06d9: ('shop_state_error', 'char @[]'), 0x06ef: ('question_mark', 'char @[]'), 0x06f1: ('help_word', 'char @[]'),
        0x06f6: ('hidden_model_text', 'char @[]'), 0x0717: ('banks_line_end', 'char @[]'), 0x0719: ('hull_error', 'char @[]'),
        0x0742: ('armor_error', 'char @[]'), 0x076c: ('chassis_error', 'char @[]'), 0x0798: ('weapon_error', 'char @[]'),
        0x07c1: ('bank_format', 'char @[]'), 0x07c8: ('empty_bank_text', 'char @[]'), 0x07d1: ('system_format', 'char @[]'),
        0x07dd: ('system_error', 'char @[]'), 0x0808: ('system_installed_format', 'char @[]'), 0x0819: ('fire_control_error', 'char @[]'),
        0x0849: ('mechanoid_userid', 'char @[]'), 0x0853: ('letter_open', 'char @[]'), 0x0856: ('letter_close', 'char @[]')},
    12: {
        0x0000: ('number_texts', 'char @[4][15]'), 0x003c: ('number_text_index', 'int @'), 0x003e: ('load_key', 'int @[2]'),
        0x0042: ('exponent_two', 'float @'), 0x0046: ('half_circle', 'float @'), 0x004a: ('pi', 'double @'),
        0x0052: ('north_text', 'char @[]'), 0x0054: ('northeast_text', 'char @[]'), 0x0055: ('east_text', 'char @[]'),
        0x0057: ('southeast_text', 'char @[]'), 0x005a: ('south_text', 'char @[]'), 0x005c: ('southwest_text', 'char @[]'),
        0x005d: ('west_text', 'char @[]'), 0x005f: ('northwest_text', 'char @[]'), 0x0062: ('no_heading_text', 'char @[]'),
        0x0064: ('victim_score_share', 'double @'), 0x006c: ('victim_cash_share', 'double @'), 0x0074: ('combat_log', 'char @[]'),
        0x008b: ('province_number_format', 'char @[]'), 0x009a: ('province_text_format', 'char @[]'), 0x009d: ('guard_won_log', 'char @[]'),
        0x00d1: ('army_won_log', 'char @[]'), 0x0109: ('one_hundred', 'float @'), 0x010d: ('effortlessly_text', 'char @[]'),
        0x011a: ('defeated_text', 'char @[]'), 0x0123: ('easily_text', 'char @[]'), 0x0133: ('handily_text', 'char @[]'),
        0x0144: ('narrowly_text', 'char @[]'), 0x0156: ('barely_text', 'char @[]'), 0x0166: ('miraculously_text', 'char @[]'),
        0x017c: ('province_read_error', 'char @[]')},
    13: {
        0x0000: ('mechanoid_headings', 'int @[8]'), 0x0010: ('ground_fire_count', 'int @'), 0x0012: ('incoming_error', 'char @[]'),
        0x005c: ('missile_error_format', 'char @[]'), 0x0072: ('outgoing_error', 'char @[]'), 0x00b6: ('hull_text', 'char @[]'),
        0x00bb: ('no_session_error', 'char @[]'), 0x00c7: ('saved_target_error', 'char @[]')},
    14: {
        0x0000: ('commands', 'Command @[52]'), 0x02d8: ('help_topics', 'HelpTopic @[113]'), 0x057e: ('province_key', 'int @[2]'),
        0x0582: ('map_cells', 'unsigned char @[450]'), 0x0744: ('current_command', 'Command far *@'),
        # the last letters of the topics AMS, FIRE, NEW and SEN: one text serves for both
        0x08de: ('word_s', 'char @[]'), 0x091c: ('word_e', 'char @[]'), 0x0968: ('word_w', 'char @[]'), 0x09a6: ('word_n', 'char @[]'),
        0x09f4: ('word_afv', 'char @[]'), 0x09f8: ('word_province', 'char @[]'), 0x0a01: ('word_nation', 'char @[]'),
        0x0a08: ('word_account', 'char @[]'), 0x0a10: ('word_borrow', 'char @[]'), 0x0a17: ('word_repay', 'char @[]'),
        0x0a1d: ('word_provinces', 'char @[]'), 0x0a27: ('superpower_text', 'char @[]'), 0x0a32: ('minor_power_text', 'char @[]'),
        0x0a3e: ('word_start', 'char @[]'), 0x0a44: ('word_stop', 'char @[]'), 0x0a49: ('no_nation_text', 'char @[]'),
        0x0a5c: ('turning_north', 'char @[]'), 0x0a69: ('line_end', 'char @[]'), 0x0a6b: ('turning_south', 'char @[]'),
        0x0a7a: ('turning_east', 'char @[]'), 0x0a88: ('turning_west', 'char @[]'), 0x0a96: ('word_ne', 'char @[]'),
        0x0a99: ('turning_northeast', 'char @[]'), 0x0aac: ('word_nw', 'char @[]'), 0x0aaf: ('turning_northwest', 'char @[]'),
        0x0ac2: ('word_se', 'char @[]'), 0x0ac5: ('turning_southeast', 'char @[]'), 0x0ad8: ('word_sw', 'char @[]'),
        0x0adb: ('turning_southwest', 'char @[]'), 0x0aee: ('map_left_border', 'char @[]'), 0x0af0: ('map_water', 'char @[]'),
        0x0af3: ('char_format', 'char @[]'), 0x0af6: ('white_char_format', 'char @[]'), 0x0afe: ('map_right_border', 'char @[]'),
        0x0b01: ('hundred_percent', 'float @'), 0x0b05: ('percent_fraction', 'double @'), 0x0b0d: ('troops_format', 'char @[]'),
        0x0b10: ('no_owner_text', 'char @[]'), 0x0b19: ('fortified_text', 'char @[]'), 0x0b23: ('open_field_text', 'char @[]'),
        0x0b2e: ('strategic_text', 'char @[]'), 0x0b38: ('normal_attack_text', 'char @[]'), 0x0b3f: ('rating_poor', 'char @[]'),
        0x0b44: ('rating_adequate', 'char @[]'), 0x0b4d: ('rating_good', 'char @[]'), 0x0b52: ('rating_superior', 'char @[]'),
        0x0b5b: ('rating_unknown', 'char @[]'), 0x0b63: ('quantity_barren', 'char @[]'), 0x0b6a: ('quantity_insignificant', 'char @[]'),
        0x0b78: ('quantity_sparse', 'char @[]'), 0x0b7f: ('quantity_light', 'char @[]'), 0x0b85: ('quantity_moderate', 'char @[]'),
        0x0b8e: ('quantity_heavy', 'char @[]'), 0x0b94: ('quantity_vast', 'char @[]'), 0x0b99: ('quantity_immense', 'char @[]'),
        0x0ba1: ('quantity_apocalyptic', 'char @[]'), 0x0bad: ('word_resources', 'char @[]'), 0x0bb7: ('word_zone', 'char @[]'),
        0x0bbc: ('target_zone_format', 'char @[]'), 0x0bca: ('zone_format', 'char @[]'), 0x0bd3: ('bearing_format', 'char @[]'),
        0x0bd6: ('unknown_model_text', 'char @[]'), 0x0be0: ('scan_right_border', 'char @[]'), 0x0be3: ('no_target_text', 'char @[]'),
        0x0be8: ('no_cover_text', 'char @[]'), 0x0bec: ('antimissile_format', 'char @[]'),
        0x0c16: ('damage_light', 'char @[]'), 0x0c1c: ('damage_moderate', 'char @[]'), 0x0c25: ('damage_heavy', 'char @[]'),
        0x0c2b: ('damage_severe', 'char @[]'), 0x0c32: ('critical_text', 'char @[]'), 0x0c3b: ('heat_cool', 'char @[]'),
        0x0c40: ('heat_normal', 'char @[]'), 0x0c47: ('heat_warm', 'char @[]'), 0x0c4c: ('heat_hot', 'char @[]'),
        0x0c50: ('heat_overheated', 'char @[]'), 0x0c5b: ('turning_format', 'char @[]'), 0x0c68: ('accelerating_format', 'char @[]'),
        0x0c7d: ('decelerating_format', 'char @[]'), 0x0c92: ('under_repair_text', 'char @[]'), 0x0ca1: ('province_not_found', 'char @[]'),
        0x0ca6: ('word_capital', 'char @[]'), 0x0cae: ('free_capital_text', 'char @[]'), 0x0ccd: ('word_factory', 'char @[]'),
        0x0cd5: ('word_troopmax', 'char @[]'), 0x0cde: ('word_farming', 'char @[]'), 0x0ce6: ('word_refining', 'char @[]'),
        0x0cef: ('word_mine', 'char @[]'), 0x0cf4: ('word_population', 'char @[]'), 0x0cff: ('word_tax', 'char @[]'),
        0x0d03: ('word_levy', 'char @[]'), 0x0d08: ('word_guard', 'char @[]'), 0x0d0e: ('word_formation', 'char @[]'),
        0x0d18: ('word_attack', 'char @[]'), 0x0d1f: ('debug_refused', 'char @[]'), 0x0d28: ('debug_usage', 'char @[]'),
        0x0d50: ('debug_mechanoid', 'char @[]'), 0x0d84: ('debug_player_head', 'char @[]'), 0x0d94: ('debug_userid', 'char @[]'),
        0x0da2: ('debug_nation', 'char @[]'), 0x0db0: ('debug_score', 'char @[]'), 0x0dbe: ('debug_ruler_score', 'char @[]'),
        0x0dcc: ('debug_combat_score', 'char @[]'), 0x0dda: ('debug_cash', 'char @[]'), 0x0de8: ('debug_kills', 'char @[]'),
        0x0df6: ('debug_population', 'char @[]'), 0x0e04: ('debug_flags', 'char @[]'), 0x0e12: ('debug_last_tank_id', 'char @[]'),
        0x0e24: ('debug_tank_head', 'char @[]'), 0x0e30: ('debug_tank_id', 'char @[]'), 0x0e40: ('debug_tank_name', 'char @[]'),
        0x0e50: ('debug_tank_model', 'char @[]'), 0x0e60: ('debug_tank_hull', 'char @[]'), 0x0e70: ('debug_tank_chassis', 'char @[]'),
        0x0e83: ('debug_tank_fire_control', 'char @[]'), 0x0e96: ('debug_tank_armor', 'char @[]'), 0x0ea7: ('debug_tank_heading', 'char @[]'),
        0x0ecc: ('debug_tank_speed', 'char @[]'), 0x0ef1: ('debug_tank_top_speed', 'char @[]'), 0x0f02: ('debug_tank_max_damage', 'char @[]'),
        0x0f14: ('debug_tank_damage', 'char @[]'), 0x0f26: ('debug_tank_province', 'char @[]'), 0x0f41: ('debug_tank_zone', 'char @[]'),
        0x0f5c: ('debug_weapons_head', 'char @[]'), 0x0f9d: ('debug_weapon', 'char @[]'), 0x0fe4: ('debug_systems_head', 'char @[]'),
        0x0fec: ('debug_system', 'char @[]'), 0x1001: ('debug_position', 'char @[]'), 0x1021: ('debug_last_attacker', 'char @[]'),
        0x1031: ('debug_incoming_head', 'char @[]'), 0x103b: ('debug_incoming', 'char @[]'), 0x1068: ('debug_outgoing_head', 'char @[]'),
        0x1072: ('debug_outgoing', 'char @[]'), 0x1092: ('word_people', 'char @[]'), 0x1099: ('word_agg', 'char @[]'),
        0x109d: ('word_score', 'char @[]'), 0x10a3: ('word_super', 'char @[]')},
    23: {   # do not quote this segment's contents
        0x0000: ('activation_records', 'ActivationRecord @[12]'), 0x0510: ('decoded_activation', 'char @[9]'),
        0x0519: ('found_record', 'ActivationRecord far *@'), 0x051d: ('blank_activation_record', 'unsigned char @[108]')},
}

# Kernel variables the shards declare for themselves, with the SDK's types (a shard's own
# declaration puts each one in a segment of its own; the SDK's would only do so for the first
# name of a list).
KERNEL = {
    'usrnum': 'int @', 'othusn': 'int @', 'nterms': 'int @', 'margc': 'int @', 'status': 'int @', 'mmucrr': 'int @',
    'user': 'struct user far *@', 'usrptr': 'struct user far *@', 'othusp': 'struct user far *@',
    'usaptr': 'struct usracc far *@', 'othuap': 'struct usracc far *@', 'genbb': 'struct btvblk far *@',
    'margv': 'char far *@[]', 'input': 'char @[]', 'sv': 'struct sysvbl @', '_ctype': 'unsigned char @[]',
}

# The texts that only a table points at: (table address, record size, records,
#   ((prefix, offset of the pointer, whether the text itself ends the name), ...)).
TABLES = [
    ((9, 0x0000), 11, 7, (('terrain_', 1, True), ('color_', 7, True))),
    ((10, 0x0000), 30, 16, (('weapon_', 0, True),)),
    ((11, 0x0000), 20, 6, (('hull_', 0, True),)),
    ((11, 0x0078), 12, 5, (('chassis_', 0, True),)),
    ((11, 0x00b4), 12, 7, (('armor_', 0, True),)),
    ((11, 0x0108), 16, 5, (('fire_control_', 0, True),)),
    ((11, 0x0158), 18, 5, (('system_code_', 0, True), ('system_', 4, True))),
    ((11, 0x01b2), 60, 14, (('model_', 0, True),)),
    ((14, 0x0000), 14, 52, (('command_', 0, True),)),
    ((14, 0x02d8), 6, 113, (('topic_', 0, True),)),
    ((23, 0x0000), 108, 12, (('activation_name_', 0, False), ('activation_text_', 4, False))),
]
COLORS = {'\033[32m': 'green', '\033[33m': 'yellow', '\033[34m': 'blue', '\033[35m': 'magenta', '\033[36m': 'cyan'}


def slug(text):
    return re.sub(r'_+', '_', re.sub(r'[^a-z0-9]+', '_', text.lower())).strip('_')


def add_table_names(ne):
    """Names of the texts the tables of TABLES point at, added to DATA."""
    target = {(r['seg'], r['off']): r['target'] for r in ne.rels}
    taken = {v[0] for d in DATA.values() for v in d.values()}
    for (seg, start), size, count, fields in TABLES:
        for i in range(count):
            for prefix, at, by_text in fields:
                t = target.get((seg, start + i * size + at))
                if t is None or t[0] != 'int': continue
                _, s, o = t
                if o in DATA[s]: continue               # shared with a text that has a name
                data = ne.segs[s - 1]['data']; text = data[o:data.index(0, o)].decode('latin1')
                if by_text:
                    word = COLORS.get(text) or slug(text)[:MAX_NAME - len(prefix)].strip('_')
                    if text == '?': word = 'question'
                    if not word: word = str(i)
                else: word = str(i)
                name = prefix + word
                if name in taken: name += f'_{i}'
                assert name not in taken, name
                taken.add(name); DATA[s][o] = (name, 'char @[]')
