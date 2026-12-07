# Garbage Collector in C
This is my garbage collector written in C from scratch with NO AI help.

Learning from the book **The Garbage Collector Handbook**.

## Description
There will be multiple garbage collectors implemented here:

### Mark - Sweep GC
Like the name, it has two main actions:
- Mark(): to mark all the live objects.
- Sweep(): to free the space from all the unmarked objects (dead ones).

"It would be easy to implement".

It's acutally not. Since C is not my native language. It's hard to learn new things from scratch.

And also, I have to simulate not only the GC, but also the heap and the Object class (myPtr struct in `main.c`).

Too many things cause my head to explode.

I simplified the `New()` (creating new object) into `myPtr_create()` which will use `myPtr_allocate()` (which uses `allocate_myPtr()` to simulate heap usage).

Why simulate the heap? Because `Sweep()` requires the GC to traverse through all the objects inside heap to find the dead one.

Therefore, to keep track of which objects having been created, I created `heap` (which is just an array of myPtr pointers).

Here is the flow of creating a `myPtr`:

```bash
[myPtr_create] create myPtr[10]
===[update_heap_cur]
[update_cur][right] found free slot at idx[10]
[myPtr_init] myPtr[addr0x6179fb451d40] = data[10]
[myPtr_add] add myPtr[10] to parent.myPtr[8]
[update_cur][right] found free slot at idx[0]
```

Once invoking creating, the object is `allocated` on heap via `myPtr_allocate` (which calls `allocate_myPtr()`).

`allocate_myPtr` will find a free slot on heap (which is an array of `myPtr` pointers) via `update_heap_cur()` (which calls `update_cur()`). The `update_cur()` scans right, then left for free slot, then write the pointer to that slot.

After that, the `myPtr` is initialized with data. On the example, it was initialized with `data=10`.

Then, the `myPtr` got added into another `myPtr` as parent for simulating references. The parent has an array of `children` pointers. And it also use `update_cur()` to find free slot on that array.

### [Coming Soon]


