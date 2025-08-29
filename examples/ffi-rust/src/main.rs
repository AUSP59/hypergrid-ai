#[repr(C)] #[derive(Copy, Clone)]
struct HgHex { q: i32, r: i32 }
#[repr(C)]
struct HgPathResult { found: i32, cost: i32, path: *const HgHex, path_len: i32 }
#[link(name="hypergrid")]
extern "C" {
    fn hg_make_uniform_grid(radius: i32, terrain_cost: i32) -> *mut core::ffi::c_void;
    fn hg_astar(g: *mut core::ffi::c_void, s: HgHex, t: HgHex) -> HgPathResult;
    fn hg_free_path_result(r: *mut HgPathResult);
    fn hg_free_grid(g: *mut core::ffi::c_void);
}
fn main(){
    unsafe{
        let g = hg_make_uniform_grid(2,1);
        let r = hg_astar(g, HgHex{q:0,r:0}, HgHex{q:2,r:-2});
        println!("found={} cost={} len={}", r.found, r.cost, r.path_len);
        let mut rr = r; hg_free_path_result(&mut rr as *mut _);
        hg_free_grid(g);
    }
}
