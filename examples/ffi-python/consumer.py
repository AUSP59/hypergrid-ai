import ctypes, os
lib = ctypes.cdll.LoadLibrary(os.path.abspath(os.path.join(os.path.dirname(__file__), "../../build/release/libhypergrid.so")))
class Hex(ctypes.Structure):
    _fields_ = [("q", ctypes.c_int), ("r", ctypes.c_int)]
class PathResult(ctypes.Structure):
    _fields_ = [("found", ctypes.c_int), ("cost", ctypes.c_int), ("path", ctypes.POINTER(Hex)), ("path_len", ctypes.c_int)]
lib.hg_make_uniform_grid.restype = ctypes.c_void_p
lib.hg_astar.restype = PathResult
g = lib.hg_make_uniform_grid(2,1)
res = lib.hg_astar(g, Hex(0,0), Hex(2,-2))
print("found", res.found, "cost", res.cost, "len", res.path_len)
lib.hg_free_path_result(ctypes.byref(res))
lib.hg_free_grid(g)
