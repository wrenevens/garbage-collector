#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
  void* data;
  size_t e_size;
  size_t size;
  size_t cap;
} Vector;

void v_init(Vector* v, size_t e_size, size_t cap);
bool v_push(Vector* v, const void* e);
void* v_get(const Vector* v, size_t i);


typedef struct Object {
  bool flag;
  Vector ptrs;
}

void object_init(Object* obj){
  obj->flag = false;
  v_init(obj->ptrs, sizeof(Object), 8);
}


int main(){
  Object root;
  object_init(&root);
  
  v_push(&root.ptrs, )

  return 0;
}

/*
   Init the vector with:
   - e_size: the size of each element in the vector
   - cap: the initial cap the vector will have
   - v: the vector ref
*/
void v_init(Vector* v, size_t e_size, size_t cap){
  v->e_size = e_size;
  v->size = 0;
  v->data = malloc(cap * e_size);
  v->cap = (v->data != NULL) ? cap : 0;
}

/*
   push an element `e` into Vector
   - if the size reachs the cap (size >= cap): realloc v->data for more data
   - if fails to allocate space: return false
*/
bool v_push(Vector* v, const void* e){ 
  if (v->size >= v->cap){
    size_t new_cap = (v->cap == 0) ? 8 : v->cap * 2;
    void* temp = realloc(v->data, new_cap * v->e_size);
    if (temp == NULL) return false;

    v->data = temp;
    v->cap = new_cap;
  }

  void* new_pos = (char*) v->data + (v->size * v->e_size);
  memcpy(new_pos, e, v->e_size);
  ++v->size;
  return true;
}

/*
   Get the value at the index i from a Vector v
*/
void* v_get(const Vector* v, size_t i){
  if (i >= v->size) return NULL;
  return (char*)v->data + (i * v->e_size);
}
