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

I simplified the `New()` (creating new object) into `myPtr_create()` which will use `myPtr_allocate()` (the entry point for GC).

Why simulate the heap? Because `Sweep()` requires the GC to traverse through all the objects inside heap to find the dead one.

Therefore, to keep track of which objects having been created, I created `heap` (which is just an array of myPtr pointers).

### [Coming Soon]


