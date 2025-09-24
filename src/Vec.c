#include "Vec.h"


size_t Vector_Get_NewCap(size_t oldCap){
	return oldCap*2;
}


void Vector_Init_(void** data,size_t* len,size_t* cap,size_t stride){
	*len=0;
	*data=NULL;
	Vector_Resize_(data,len,cap,stride,VEC_INIT_SIZE);
}
void Vector_Free_(void** data,size_t* len,size_t* cap,size_t stride){
	(void)stride;
	if(*data)
		FREE(*data);
	*len=0;
	*cap=0;
	*data=NULL;
}
void Vector_Resize_(void** data,size_t* len,size_t* cap,size_t stride,size_t newCap){
	(void)len;
	(void)stride;
	*cap=newCap;
	*data=REALLOC(*data,(*cap)*stride);
}
void Vector_Compact_(void** data,size_t* len,size_t* cap,size_t stride){
	Vector_Resize_(data,len,cap,stride,*len);
}
void Vector_Reserve_(void** data,size_t* len,size_t* cap,size_t stride,size_t newCap){
	if(*cap<=newCap){
		Vector_Resize_(data,len,cap,stride,newCap);
	}
}
void Vector_Truncate_(void** data,size_t* len,size_t* cap,size_t stride,size_t newLen){
	(void)data;
	(void)cap;
	(void)stride;
	if(*len>newLen){
		*len=newLen;
	}
}
void Vector_Splice_(void** data,size_t* len,size_t* cap,size_t stride,size_t start,size_t n){
	(void)cap;
	size_t end=start+n;
	if(end>*len)end=*len;
	if(*len==end-start)return;
	*len=end-start;
	MEMMOVE(
			*data,
			*data+start*stride,
			((*len)*stride)
		   );
}
int Vector_Find_(void** data,size_t* len,size_t* cap,size_t stride,void* val,compareFunc func){
	(void)len;
	(void)cap;
	for(size_t i=0;i<*len;i++){
		void* ptr=*data+i*stride;
		if(func(ptr,val)==0){
			return i;
		}
	}
	return -1;
}
void Vector_Expand_(void** data,size_t* len,size_t* cap,size_t stride){
	size_t newcap=*cap;
	if(*cap==0){
		newcap=VEC_INIT_SIZE;
	}else{
		newcap=Vector_Get_NewCap(newcap);
	}
	if(*len>=*cap){
		Vector_Resize_(data,len,cap,stride,newcap);
	}
}
void* Vector_Append_(void** data,size_t* len,size_t* cap,size_t stride,void* val){
	if(*len==*cap){
		Vector_Resize_(data,len,cap,stride,Vector_Get_NewCap(*cap));
	}
	void* ptr=*data+((stride)*(*len));
	MEMMOVE(ptr,val,stride);
	return ptr;
}
void* Vector_AppendArr_(void** data,size_t* len,size_t* cap,size_t stride,void* arr,size_t arrlen){
	Vector_Reserve_(data,len,cap,stride,*len+arrlen);
	void* ptr=*data+((stride)*(*len));
	MEMMOVE(ptr,arr,stride*arrlen);
	return ptr;
}
