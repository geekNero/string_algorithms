### Points of investigation based on code flow

- Constant type castings from 64 to 128 bit and back.
- Plethora of Modulo operations.
- Vector allocation.

#### Code path
-> Query hash:
  Query hash workflow is called for every incrementing power of 2. Repeatedly converting a block and extracting hash of a few characters can
  be disruptive.

-> Determinstically finding a offset, we might able to save space on a second loop.
 
