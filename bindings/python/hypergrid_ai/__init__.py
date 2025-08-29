# Lightweight Python bindings for HyperGrid-AI using ctypes.
# Build & install the C library (libhypergridc) first, then: pip install .
import os, sys, json, ctypes, ctypes.util, platform

def _load_lib():
    env = os.environ.get('HYPERGRID_LIB')
    names = ['hypergridc', 'libhypergridc']
    if env and os.path.exists(env):
        return ctypes.CDLL(env)
    for n in names:
        path = ctypes.util.find_library(n)
        if path:
            try:
                return ctypes.CDLL(path)
            except OSError:
                pass
    # try common names in current folder
    suffix = {'Linux':'.so', 'Darwin':'.dylib', 'Windows':'.dll'}[platform.system()]
    for n in names:
        p = os.path.join(os.getcwd(), n + suffix)
        if os.path.exists(p):
            return ctypes.CDLL(p)
    raise RuntimeError('hypergridc library not found. Set HYPERGRID_LIB to the full path.')

_lib = _load_lib()
_lib.hg_version.restype = ctypes.c_char_p
_lib.hg_astar_plan.argtypes = [ctypes.c_char_p, ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_int]
_lib.hg_astar_plan.restype = ctypes.c_void_p
_lib.hg_cbs_plan.argtypes = [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_int, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_int, ctypes.c_int]
_lib.hg_cbs_plan.restype = ctypes.c_void_p
_lib.hg_free.argtypes = [ctypes.c_void_p]
_lib.hg_free.restype = None

def version() -> str:
    return _lib.hg_version().decode('utf-8')

def astar_plan(map_text: str, start, goal) -> dict:
    buf = _lib.hg_astar_plan(map_text.encode('utf-8'), int(start[0]), int(start[1]), int(goal[0]), int(goal[1]))
    if not buf: raise RuntimeError('A* planning failed')
    try:
        s = ctypes.cast(buf, ctypes.c_char_p).value.decode('utf-8')
        return json.loads(s)
    finally:
        _lib.hg_free(buf)

def cbs_plan(map_text: str, agents_json: str, allow_wait=True, objective='soc', heuristic='card', max_nodes=10000, hold_goals=False) -> dict:
    buf = _lib.hg_cbs_plan(map_text.encode('utf-8'), agents_json.encode('utf-8'), int(bool(allow_wait)),
                           objective.encode('utf-8'), heuristic.encode('utf-8'), int(max_nodes), int(bool(hold_goals)))
    if not buf: raise RuntimeError('CBS planning failed')
    try:
        s = ctypes.cast(buf, ctypes.c_char_p).value.decode('utf-8')
        return json.loads(s)
    finally:
        _lib.hg_free(buf)
