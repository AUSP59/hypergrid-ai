// SPDX-License-Identifier: Apache-2.0
use libc::{c_int};
extern "C" {
    pub fn hg_astar_path_length(width: c_int, height: c_int, sx: c_int, sy: c_int, gx: c_int, gy: c_int) -> c_int;
}
pub fn astar_path_length(width:i32, height:i32, sx:i32, sy:i32, gx:i32, gy:i32)->i32 {
    unsafe { hg_astar_path_length(width, height, sx, sy, gx, gy) }
}
