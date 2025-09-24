#include "Vec.h"

inline int Vector_Get_NewCap(int oldCap){
	return oldCap*2;
}
void Vector_Init_(void** data,int* len,int* cap){
	*cap=VEC_INIT_SIZE;
	*data=REALLOC(data,*cap);
	*len=0;
}
void Vector_Free_(void** data,int* len,int* cap){
	FREE(*data);
	*len=0;
	*cap=0;
}
void Vector_Resize_(void** data,int* len,int* cap,int newCap){
	*cap=newCap;
	data=REALLOC(data,*cap);
}
void Vector_Reserve_(void** data,int* len,int* cap,int newCap){
	if(*cap>=newCap){
		Vector_Resize_(data,len,cap,newCap);
	}
}

void* Vector_Append_(void** data,int* len,int*cap,int stride,void* val){
	if(*len==*cap){
		Vector_Resize_(data,len,cap,Vector_Get_NewCap(*cap));
	}
	void* ptr=data+((stride)*(*len));
	MEMCPY(ptr,val,stride);
	return ptr;
}
void* Vector_Pop_(void** data,int* len,int*cap,int stride,void* val){
	if(*len<=0)return NULL;
	void* ptr=data+((stride)*(*len));
	(*len)--;
	return ptr;
}
