package main
/*
#cgo LDFLAGS: -L../../build/release -lhypergrid
#include "hypergrid/c_api.h"
*/
import "C"
import "fmt"
func main() {
  g := C.hg_make_uniform_grid(2, 1)
  s := C.hg_hex{q:0, r:0}; t := C.hg_hex{q:2, r:-2}
  r := C.hg_astar(g, s, t)
  fmt.Printf("found=%d cost=%d len=%d\n", int(r.found), int(r.cost), int(r.path_len))
  C.hg_free_path_result(&r); C.hg_free_grid(g)
}
