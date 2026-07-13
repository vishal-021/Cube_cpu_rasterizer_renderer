#ifndef VECTOR_H
#define VECTOR_H
typedef struct {
    float x;
    float y;
   
} vector2_t;

typedef struct {
    float x;
    float y;
    float z;
} vector3_t;

vector3_t vect3_rotate_x(vector3_t v,float angle);
vector3_t vect3_rotate_y(vector3_t v,float angle);
vector3_t vect3_rotate_z(vector3_t v,float angle);

#endif

