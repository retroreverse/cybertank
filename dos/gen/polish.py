"""Reviewable source polish; every control-flow experiment is gated by whole-DLL comparison."""
import re

# The damage_tank rewrite passed fdiff and the complete file comparison.

DESCRIPTIONS = {
    'module_input': 'Route input through the module state machine.',
    'module_logon': 'Show the configured game notices when a user logs on.',
    'module_hangup': 'Release the session when a user hangs up.',
    'module_delete_user': 'Delete the departing user account.',
    'module_midnight': 'Run the nightly province and account updates.',
    'tax_revenue': 'Calculate the province tax revenue.',
    'day_of_week': 'Return the current weekday.',
    'module_shutdown': 'Close the module files at shutdown.',
    'module_status': 'Handle the kernel status callback.',
    'impact_not_a_missile': 'Reject an impact callback for a weapon without missiles.',
    'missile_impact': 'Apply a missile hit to its target.',
    'nuclear_impact': 'Apply the nuclear blast to the target area.',
    'devastate_zone': 'Destroy the buildings and forces in a zone.',
    'has_prefix': 'Test whether the text starts with the requested prefix.',
    'tank_distance': 'Measure the distance between two tanks.',
    'zone_distance': 'Measure the distance between two zone positions.',
    'tank_bearing': 'Find the bearing from one tank to another.',
    'zone_bearing': 'Find the bearing between two zone positions.',
    'heading_name': 'Return the compass name for a heading.',
    'nearest_heading': 'Round a bearing to the nearest heading.',
    'terrain_cover': 'Return the cover offered by the current terrain.',
    'in_neutral_zone': 'Test whether the tank occupies the neutral province.',
    'victory_text': 'Choose the victory description from the opposing strengths.',
    'movement_tick': 'Advance the tanks for this movement tick.',
    'weapons_tick': 'Advance weapon reloads and missiles for this tick.',
    'mechanoid_tick': 'Advance the automated opponents for this tick.',
    'ground_forces_tick': 'Advance the province ground forces for this tick.',
    'ground_forces_fire': 'Resolve fire from the province ground forces.',
    'game_input': 'Find and dispatch a game command.',
    'bank_borrow': 'Apply a bank loan to the account.',
    'bank_repay': 'Repay the account loan from its cash.',
    'rating_text': 'Choose the description for a rating.',
    'percent_text': 'Choose the description for a percentage.',
    'quantity_text': 'Choose the description for a quantity.',
    'target_tank': 'Select another tank as the weapon target.',
    'target_bearing': 'Aim the weapons along a bearing.',
    'target_zone': 'Aim the weapons at a zone.',
    'target_troops': 'Select the province troops as the weapon target.',
    'target_resources': 'Select province resources as the weapon target.',
    'heat_text': 'Choose the description for a heat level.',
    'debug_tank': 'Display the tank record for sysop inspection.',
}

def function(text, name, segment, offset):
    if name == 'damage_tank':
        text = text.replace('goto flush;', 'send_to_channel(actor->channel); return;').replace('flush:', '')
    text = re.sub(r'\bgoto\s+\w+;', lambda m: m[0] + ' /* (sic) Shared branch target preserves Borland jump layout. */', text)
    if name.startswith('cmd_'):
        sentence = 'Handle the ' + name[4:].replace('_', ' ').upper() + ' command.'
    else:
        words = name.replace('__', '_').split('_')
        verbs = {'init': 'Initialise', 'count': 'Count', 'list': 'List', 'create': 'Create', 'reset': 'Reset', 'update': 'Update', 'read': 'Read', 'find': 'Find', 'fire': 'Fire', 'launch': 'Launch', 'attack': 'Attack', 'install': 'Install', 'show': 'Show', 'save': 'Save', 'send': 'Send', 'format': 'Format', 'damage': 'Damage', 'destroy': 'Destroy', 'load': 'Load', 'turn': 'Turn', 'change': 'Change', 'move': 'Move', 'reload': 'Reload', 'advance': 'Advance', 'repair': 'Repair', 'run': 'Run', 'draw': 'Draw', 'describe': 'Describe', 'select': 'Select', 'check': 'Check', 'decode': 'Decode'}
        if words[0] in verbs: sentence = verbs[words[0]] + ' ' + ' '.join(words[1:]) + '.'
        else: sentence = 'Provide the ' + ' '.join(words) + ' routine.'
    if name in DESCRIPTIONS: sentence = DESCRIPTIONS[name]
    elif name.startswith('can_buy_'): sentence = 'Check whether the selected ' + name[8:].replace('_', ' ') + ' can be bought.'
    elif name.startswith('shop_'): sentence = 'Handle the tank shop ' + name[5:].replace('_', ' ') + ' step.'
    return '/*\n * ' + sentence + f'\n * Original address: {segment:02X}:{offset:04X}.\n */\n' + text
