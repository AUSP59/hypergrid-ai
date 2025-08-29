# CLI JSON Output Schema (informal)
```json
{
  "found": true,
  "cost": 0,
  "algo": "astar|bidir",
  "path": [{"q":0,"r":0}, ...]
}
```
Fields are stable in 1.x. Additional fields may be added with backward compatibility.
