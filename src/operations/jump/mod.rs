use crate::{Map, TILE_SIZE, Vector2, terrain};

// World units and seconds. Peak rise = speed² / (2 * gravity) = 36 units.
// Even from level h the eye stays below a standard wall (80 + 36 + 128 < 256).
const LAUNCH_SPEED: f32 = 240.0;
const GRAVITY: f32 = 800.0;
// Allow for accumulated floating-point roundoff at touchdown.
const CONTACT_EPSILON: f32 = 0.001;

#[repr(C)]
pub struct JumpState {
    feet: f32,
    velocity: f32,
    airborne: bool,
}

#[unsafe(export_name = "StartJump")]
pub extern "C" fn start_jump(map: &Map, position: Vector2) -> JumpState {
    JumpState {
        feet: terrain::underfoot(map, position),
        velocity: LAUNCH_SPEED,
        airborne: true,
    }
}

#[unsafe(export_name = "ClearsGround")]
pub extern "C" fn clears_ground(jump: JumpState, level: i8) -> bool {
    jump.feet >= terrain::height(level)
}

impl JumpState {
    fn height_at(&self, dt: f32) -> f32 {
        self.feet + (self.velocity - 0.5 * GRAVITY * dt) * dt
    }
}

fn crossing_time(from: Vector2, to: Vector2, dt: f32) -> Option<f32> {
    let (a, b) = if from.x != to.x {
        (from.x, to.x)
    } else {
        (from.y, to.y)
    };
    let start = (a / TILE_SIZE).floor();
    let end = (b / TILE_SIZE).floor();
    if start == end {
        return None;
    }
    let boundary = start.max(end) * TILE_SIZE;
    Some(dt * (boundary - a) / (b - a))
}

// The centre of the footprint determines which tile supports the player.
// Sample the arc when that centre crosses the boundary between two tiles.
#[unsafe(export_name = "CanCrossLedge")]
pub extern "C" fn can_cross_ledge(
    jump: JumpState,
    map: &Map,
    from: Vector2,
    to: Vector2,
    dt: f32,
) -> bool {
    let Some(contact) = crossing_time(from, to, dt) else {
        return true;
    };
    let source = terrain::underfoot(map, from);
    let target = terrain::underfoot(map, to);
    let feet = jump.height_at(contact);
    if feet < source && jump.velocity - GRAVITY * contact < 0.0 {
        // Already landed before the crossing. Apply ordinary step limits.
        return terrain::can_step(
            map,
            from,
            (to.x / TILE_SIZE) as i32,
            (to.y / TILE_SIZE) as i32,
        );
    }
    feet >= target
}

// A descent is a fall if the same ledge would be too high to walk back up.
#[unsafe(export_name = "CheckDrop")]
pub extern "C" fn check_drop(
    jump: &mut JumpState,
    map: &Map,
    from: Vector2,
    to: Vector2,
    remaining: &mut f32,
) {
    let Some(contact) = crossing_time(from, to, *remaining) else {
        return;
    };
    if terrain::can_step(
        map,
        to,
        (from.x / TILE_SIZE) as i32,
        (from.y / TILE_SIZE) as i32,
    ) {
        return;
    }
    let source = terrain::underfoot(map, from);
    // A jump that clears the edge keeps its existing trajectory.
    if jump.airborne && (jump.velocity > GRAVITY * contact || jump.height_at(contact) > source) {
        return;
    }
    *jump = JumpState {
        feet: source,
        velocity: 0.0,
        airborne: true,
    };
    *remaining -= contact;
}

#[unsafe(export_name = "AdvanceJump")]
pub extern "C" fn advance_jump(
    mut jump: JumpState,
    map: &Map,
    position: Vector2,
    dt: f32,
) -> JumpState {
    if !jump.airborne || dt <= 0.0 {
        return jump;
    }
    // Integrate constant gravity exactly. Crossing a drop changes the landing
    // height without moving the arc up or down with the ground.
    jump.feet = jump.height_at(dt);
    jump.velocity -= GRAVITY * dt;
    let floor = terrain::underfoot(map, position);
    if jump.velocity <= 0.0 && jump.feet <= floor + CONTACT_EPSILON {
        jump.feet = floor;
        jump.velocity = 0.0;
        jump.airborne = false;
    }
    jump
}
