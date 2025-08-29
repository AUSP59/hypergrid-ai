---- MODULE AStar ----
EXTENDS Naturals, Sequences

CONSTANTS W, H
VARIABLES s, g, path

ValidCoord(x, y) == x \in 0..(W-1) /\ y \in 0..(H-1)
Adj(a, b) == \/ a.x = b.x /\ a.y = b.y+1
              \/ a.x = b.x /\ a.y = b.y-1
              \/ a.x = b.x+1 /\ a.y = b.y
              \/ a.x = b.x-1 /\ a.y = b.y
              \/ a.x = b.x+1 /\ a.y = b.y-1
              \/ a.x = b.x-1 /\ a.y = b.y+1

Init == /\ Len(path) >= 1 /\ Head(path) = s /\ ValidCoord(s.x, s.y) /\ ValidCoord(g.x, g.y)
Next == /\ \A i \in 1..(Len(path)-1): Adj(path[i-1], path[i])
Spec == Init /\ []Next
THEOREM Connectivity == Spec => Head(path) = s /\ Tail(path)[Len(Tail(path))] = g
====
