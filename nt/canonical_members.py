"""Use the DOS CYBTANK.H vocabulary in the NT shard views.

Only identifiers change. Partial records, NT integer widths, signedness,
overlapping table views and each shard's deliberately distinct types stay put.
pycparser supplies member-expression types; its C printer is never used.
"""
import os
from pathlib import Path
import re

from pycparser import c_ast, c_parser

HERE = Path(__file__).resolve().parent


def names(text):
    return dict(item.split(':') for item in text.split())


COORDINATES = names('x:prov_row y:prov_col row:zone_row column:zone_col')
AIM = names('aim_x:aim_prov_row aim_y:aim_prov_col aim_row:aim_zone_row aim_column:aim_zone_col')
ACCOUNT = names('income:population highest_tank_id:last_tank_id')
SESSION = dict(AIM, **names('encryption_key:encrypt_key self_destruct_timer:self_destruct exit_ticks:combat_timer map:province'))
TANK = dict(COORDINATES, **names('number:id desired_heading:new_heading desired_speed:new_speed'))
PROVINCE = names('x:row y:col farming_percent:farming_labor refining_percent:refining_labor mining_percent:mining_labor grain_resource:grain_quality oil_resource:oil_quality mineral_resource:mineral_quality grain_stock:grain oil_stock:oil mineral_stock:minerals troop_limit:max_troops flags:orders')
FIRE_CONTROL = names('range:target_range scan_range:sight_range')
WEAPON = names('ammo_capacity:max_ammo flight_speed:speed blast_damage:damage launch:fire')
MODEL = names('reward:kill_score')
MEMBERS = {
    # The shared headers retain sparse ABI views. These spans have known
    # contents in fuller views; do not label them as unexplained fields.
    'user': names('unknown04:host_timing unknown14:host_keys unknown20:host_session_state'),
    'CtUser': names('unknown00:session_header unknown08:session_state'),
    'CtMap': names('unknown00:province_header cells:terrain'),
    'CtPosition': names('unknown00:tank_header coordinate_x:prov_row coordinate_y:prov_col row:zone_row column:zone_col'),
    'CtActor': names('unknown00:session_state map:province position:tank'),
    'CtTerrain': names('flags:symbol property:cover unknown0c:color_pointer_bytes'),
    'NtTank': names('prefix:tank_header x:prov_row y:prov_col row:zone_row column:zone_col'),
    'NtUser': names('pad03:alignment_byte unknown08:session_state map:province'),
    'NtHostUser': names('prefix:host_state'),
    'CtAccount': dict(ACCOUNT, **names('earnings:ruler_score other_earnings:combat_score credits:cash bank_debt:debt')),
    'Account': dict(ACCOUNT, **names('credits:cash alias:nation total:debt')),
    'P3Account': dict(ACCOUNT, **names('owner:userid credits:cash games:last_tank_id')),
    'P4Profile': dict(ACCOUNT, **names('name:userid total_score:combat_score title:nation')),
    'P05Account': dict(ACCOUNT, **names('name:userid level:kills title:nation bank:debt deposited:total_borrowed')),
    'CtProfile07': dict(ACCOUNT, **names('name:userid balance:score score:ruler_score wins:combat_score credits:cash rank:kills account:population description:nation purchases:debt')),
    'CtTankRecord': dict(TANK, **names('type:model skill:fire_control skill_damage:fire_control_damage max_hits:max_damage status_flags:ecm_flags ecm_reload:ecm_timer ecm_cooldown:ecm_counter ecm_ammo:ecm_value')),
    'Vehicle': dict(TANK, **names('owner:userid template_id:model armor:chassis armor_damage:chassis_damage engine:armor armor_capacity:top_speed armor_value:terrain_limit current_speed:speed speed:max_damage damage_taken:damage extras:systems')),
    'P3Tank': dict(TANK, **names('owner:userid game:id chassis:model drive:chassis drive_damage:chassis_damage armor:fire_control armor_damage:fire_control_damage armor_type:armor health:heading max_health:new_heading heading:terrain_limit max_speed:new_speed max_hits:max_damage status:flags guns:weapons weapons:systems')),
    'P4Position': dict(TANK, **names('owner:userid engine:chassis engine_damage:chassis_damage drive:fire_control drive_damage:fire_control_damage armor_type:armor armor:max_damage')),
    'P05Tank': dict(TANK, **names('owner:userid class_id:fire_control class_damage:fire_control_damage armor_type:armor direction:new_heading speed:top_speed current_speed:speed armor:max_damage status:flags')),
    'Ct06Vehicle': dict(TANK, **names('owner:userid shield:model chassis:hull type:chassis busy:chassis_damage weapon:fire_control weapon_busy:fire_control_damage facing:heading heading:new_heading aim:speed speed:new_speed target_x:prov_row target_y:prov_col max_health:max_damage rating:kills mounts:weapons')),
    'CtVehicle07': dict(TANK, **names('owner:userid model:id drive:model armor:hull engine:chassis engine_damage:chassis_damage armor_type:armor wanted_heading:new_heading wanted_speed:new_speed maximum_health:max_damage health:damage equipment:systems')),
    'CtWeaponSlot': names('reload:reload_time cooldown:load_timer'),
    'Mount': names('damage_taken:damage damage:reload_time capacity:ammo'),
    'P3Weapon': names('kind:type timer:damage power:reload_time range:load_timer charge:ammo'),
    'P4Equipment': names('timer:reload_time reload:load_timer charge:ammo'),
    'P05Equipment': names('kind:type cooldown:load_timer shots:ammo'),
    'Ct06Slot': names('busy:damage loading:load_timer rounds:ammo'),
    'CtEquipment': names('busy:damage'),
    'CtSession': dict(SESSION, **names('mode:target_type active:combat_timer')),
    'Player': dict(SESSION, **names('state:target_type sector:province vehicle:tank')),
    'P3User': dict(SESSION, **names('team:target mode:target_type target:last_attacker slots:incoming')),
    'P4Actor': dict(SESSION, **names('state:target_type attacker:last_attacker timer:self_destruct cooldown:combat_timer shots:incoming area_shots:outgoing profile:account position:tank')),
    'P05User': dict(SESSION, **names('team:encrypt_key state:target_type damage_source:last_attacker countdown:self_destruct')),
    'Ct06Player': dict(SESSION, **names('id:channel marker:letter turn:target command:target_type destination_x:aim_prov_row destination_y:aim_prov_col destination_row:aim_zone_row destination_column:aim_zone_col score:account vehicle:tank')),
    'CtActor07': dict(SESSION, **names('target_mode:target_type busy:combat_timer stock:incoming slots:outgoing profile:account vehicle:tank')),
    'CtIncoming': names('type:weapon source:attacker'),
    'CtOutgoing': dict(COORDINATES, **names('type:weapon')),
    'Incoming': names('type:weapon source:attacker'),
    'P4Shot': names('kind:weapon source:attacker'),
    'P4AreaShot': dict(COORDINATES, **names('kind:weapon')),
    'CtStock': names('type:weapon source:attacker'),
    'CtWorld': names('x:row y:col cells:terrain cell_flags:buildings status:loyalty risk_multiplier:aggression population_rate:farming_labor industry_rate:refining_labor output_rate:mining_labor population_base:grain_quality industry_base:oil_quality output_base:mineral_quality population:grain industry:oil output:minerals credits:population invested:troops investment_limit:max_troops credit_rate:growth_rate investment_rate:levy_rate happiness:tax_rate tax_rate:orders production:nukes'),
    'Sector': dict(PROVINCE, **names('explored:buildings supply1:grain supply2:oil supply3:minerals strength:troops defense:guard_troops reserve:army_troops')),
    'P4Map': names('x:row y:col cells:terrain flags:buildings'),
    'P05Map': dict(PROVINCE, **names('cells:terrain cell_flags:buildings severity:loyalty hazard:aggression')),
    'P05Record': dict(PROVINCE, **names('title:name cells:terrain cell_flags:buildings score:population cash:troops level:nukes')),
    'CtMap07': dict(PROVINCE, **names('name:owner province_name:name cells:terrain cell_flags:buildings capacity:aggression limit:population ammunition:nukes')),
    'CtGeneral': names('count:days_used'),
    'CtTankType': MODEL,
    'Preset': dict(MODEL, **names('armor:chassis engine:armor extras:systems')),
    'P3Chassis': dict(MODEL, **names('engine:hull gun:chassis armor:fire_control radar:armor slots:weapons weapons:systems probability:spawn_chance')),
    'P4Model': dict(MODEL, **names('cash:price')),
    'Ct06Shield': MODEL,
    'CtWeapon': WEAPON,
    'Weapon': dict(WEAPON, **names('capacity:max_ammo damage:reload_time blast_range:blast_radius')),
    'P4Weapon': dict(WEAPON, **names('fire:impact max_charge:max_ammo delay:speed')),
    'P05WeaponType': dict(WEAPON, **names('minimum:range maximum:blast_radius')),
    'Ct06Gun': WEAPON,
    'CtStockType': dict(WEAPON, **names('unit_size:speed')),
    'CtSkill': FIRE_CONTROL,
    'P3Armor': FIRE_CONTROL,
    'P4Drive': FIRE_CONTROL,
    'P05TankClass': dict(FIRE_CONTROL, **names('chance:accuracy')),
    'Ct06Weapon': FIRE_CONTROL,
    'CtFuelType': FIRE_CONTROL,
    'Hull': names('slots:weapon_banks armor_limit:min_chassis speed:max_damage'),
    'Ct06Chassis': names('minimum_chassis:min_chassis hit_points:max_damage'),
    'CtDriveType': names('minimum_chassis:min_chassis hit_points:max_damage'),
    'P4Engine': names('max_speed:top_speed'),
    'Ct06VehicleType': names('max_speed:top_speed'),
    'CtArmor': names('hit_points:damage_bonus resistance:immunity'),
    'Engine': names('speed:damage_bonus resistance:immunity'),
    'Ct06Armor': names('hit_points:damage_bonus resistance:immunity'),
    'Accessory': names('name:code description:name max_charge:timer max_reload:counter'),
    'P3WeaponType': names('power:timer range:counter'),
    'P4System': names('max_charge:timer max_reload:counter'),
    'Ct06SystemType': names('name:code description:name max_charge:timer max_reload:counter'),
    'CtEquipmentType': names('max_charge:timer max_reload:counter'),
    'P4Terrain': names('character:symbol property:cover'),
    'CtTerrain07': names('character:symbol property:cover'),
    'fire_control': FIRE_CONTROL,
    'fire_controls': FIRE_CONTROL,
    'defense_system': names('max_charge:timer max_reload:counter'),
    'defense_systems': names('max_charge:timer max_reload:counter'),
    'armor_type': names('hit_points:damage_bonus resistance:immunity'),
    'chassis_type': names('max_speed:top_speed'),
    'tank_model': MODEL,
}


def canonicalize(source):
    """Rename declarations and typed member references at their source positions."""
    from humanize_sources import LEXEMES
    prelude = ('typedef int FILE;\ntypedef int va_list;\n' +
               (Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'src/common.h').read_text() + '\n' +
               (Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'src/nt.h').read_text() + '\n')
    joined = prelude + source
    joined = LEXEMES.sub(lambda m: ''.join('\n' if c == '\n' else ' ' for c in m.group())
                        if m.group().startswith(('/*', '//')) else m.group(), joined)
    def macro_expression(match):
        prefix, body = match.groups()
        if '->' not in body:
            return match.group()
        # Parse object-like macros in their declaration context as well. Keep
        # the expression's column so every AST coordinate still names the
        # original text; the wrapper exists only in the parser input.
        return 'void m(){'.ljust(len(prefix)) + body + ';}'
    joined = re.sub(r'^([ \t]*#define[ \t]+[A-Za-z_]\w*[ \t]+)([^\n]*)',
                    macro_expression, joined, flags=re.M)
    joined = re.sub(r'^[ \t]*#.*', lambda m: ' ' * len(m.group()), joined, flags=re.M)
    joined = re.sub(r'__declspec\([^)]*\)|\b(?:__cdecl|__stdcall|__far|__near|far|near|_loadds)\b',
                    lambda m: ' ' * len(m.group()), joined)
    tree = c_parser.CParser().parse(joined)
    line_starts = [0] + [m.end() for m in re.finditer('\n', prelude + source)]
    typedefs, tags, record_names = {}, {}, {}
    scopes = [{}]
    replacements = {}

    def at(node, old, new):
        if old == new or node.coord is None:
            return
        start = line_starts[node.coord.line - 1] + node.coord.column - 1 - len(prelude)
        if start < 0:
            return
        match = re.search(r'\b' + re.escape(old) + r'\b', source[start:])
        if match is None:
            raise ValueError('cannot locate member ' + old)
        start += match.start()
        previous = replacements.setdefault(start, (old, new))
        if previous != (old, new):
            raise ValueError('conflicting member renames')

    def record(kind):
        seen = set()
        while kind is not None:
            if isinstance(kind, c_ast.TypeDecl):
                kind = kind.type
            elif isinstance(kind, c_ast.IdentifierType) and len(kind.names) == 1 and kind.names[0] not in seen:
                seen.add(kind.names[0])
                kind = typedefs.get(kind.names[0])
            elif isinstance(kind, (c_ast.Struct, c_ast.Union)):
                return kind if kind.decls is not None else tags.get(kind.name, kind)
            else:
                return kind
        return None

    def infer(node):
        if isinstance(node, c_ast.ID):
            return next((scope[node.name] for scope in reversed(scopes) if node.name in scope), None)
        if isinstance(node, c_ast.Cast):
            return node.to_type.type
        if isinstance(node, c_ast.ArrayRef):
            kind = record(infer(node.name))
            return kind.type if isinstance(kind, (c_ast.ArrayDecl, c_ast.PtrDecl)) else None
        if isinstance(node, c_ast.UnaryOp):
            kind = record(infer(node.expr))
            if node.op == '*':
                return kind.type if isinstance(kind, c_ast.PtrDecl) else None
            if node.op == '&':
                return c_ast.PtrDecl([], kind)
            return kind
        if isinstance(node, c_ast.StructRef):
            kind = record(infer(node.name))
            if node.type == '->':
                kind = record(kind.type) if isinstance(kind, c_ast.PtrDecl) else None
            if isinstance(kind, (c_ast.Struct, c_ast.Union)):
                field = next((d for d in kind.decls or [] if d.name == node.field.name), None)
                if field:
                    table = MEMBERS.get(record_names.get(id(kind), kind.name), {})
                    at(node.field, field.name, table.get(field.name, field.name))
                    return field.type
        if isinstance(node, c_ast.BinaryOp) and node.op in ('+', '-'):
            left = infer(node.left)
            return left if isinstance(record(left), (c_ast.PtrDecl, c_ast.ArrayDecl)) else infer(node.right)
        if isinstance(node, c_ast.TernaryOp):
            return infer(node.iftrue) or infer(node.iffalse)
        return None

    class Visitor(c_ast.NodeVisitor):
        def visit_Typedef(self, node):
            typedefs[node.name] = node.type
            kind = record(node.type)
            if isinstance(kind, (c_ast.Struct, c_ast.Union)) and kind.decls and (
                    node.name in MEMBERS or id(kind) not in record_names):
                record_names[id(kind)] = node.name
            self.generic_visit(node)

        def visit_Struct(self, node):
            if node.decls:
                if node.name:
                    tags[node.name] = node
                table = MEMBERS.get(record_names.get(id(node), node.name), {})
                for field in node.decls:
                    at(field, field.name, table.get(field.name, field.name))
                    # Fields belong to the record, not the C variable scope.
                    self.visit(field.type)

        visit_Union = visit_Struct

        def visit_Decl(self, node):
            if node.name:
                scopes[-1][node.name] = node.type
            self.generic_visit(node)

        def visit_FuncDef(self, node):
            scopes[0][node.decl.name] = node.decl.type
            scopes.append({})
            if node.decl.type.args:
                for param in node.decl.type.args.params:
                    self.visit(param)
            self.visit(node.body)
            scopes.pop()

        def visit_Compound(self, node):
            scopes.append({})
            self.generic_visit(node)
            scopes.pop()

        def visit_StructRef(self, node):
            infer(node)
            self.visit(node.name)

    Visitor().visit(tree)
    for start, (old, new) in sorted(replacements.items(), reverse=True):
        if source[start:start + len(old)] != old:
            raise ValueError('member coordinate does not name ' + old)
        source = source[:start] + new + source[start + len(old):]
    return source
