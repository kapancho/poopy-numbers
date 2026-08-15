

#include <iostream>

#include "ops.h"
#include "ptr.h"

// IMPLEMENTATION(locked_t<type>)
namespace ptr {

template <class type> locked_t<type>::locked_t() : _local(true) { _ptr = new type; }
template <class type> locked_t<type>::locked_t(type* __ptr) : _local(false), _ptr(__ptr) {}
template <class type> bool locked_t<type>::init(type* __ptr) { if(!_local && !_ptr) { _ptr = __ptr; return false; } return true; }
template <class type> type* locked_t<type>::ptr(type* __ptr) { if(!_local){ _ptr = __ptr; } return _ptr; }
template <class type> type* locked_t<type>::ptr() const { return _ptr; }
template <class type> locked_t<type>::~locked_t(){ if(_local) { delete _ptr; _ptr = 0; _local = false; } };

// IMPLEMENTATION(list_t<type>)

template <class type> list_t<type>::list_t() : _size(0) { locked_t<type>(); }
template <class type> list_t<type>::list_t(unsigned int __size): _size(__size) { init(__size); }
template <class type> list_t<type>::list_t(type* __ptr, unsigned int __size): _size(__size) { init(__ptr, __size); }
template <class type> bool list_t<type>::init(unsigned int __size) { if(!_ptr) { _ptr = new type[__size]; if(_ptr) { _local = true; _size = __size; return false; } else { _size = 0; } return true; } }
template <class type> bool list_t<type>::init(type *__ptr, unsigned int __size) { if(!_ptr){_size = __size; _ptr = __ptr; _local = false; return false; } return true; }
template <class type> list_t<type>::~list_t() { }

template <class type> unsigned int list_t<type>::size() const { return _size; } 

template <class type> bool list_t<type>::copy( const list_t<type> &rvalue ) {
  if(_size==rvalue._size) {
    for(unsigned int i=0;i<_size;i++) {
      _ptr[i] = rvalue._ptr[i];
    }
    return false;
  }
  return true;
}

template <class type> const type list_t<type>::read(unsigned int offset) const { return _ptr[offset % _size]; }
template <class type> type &list_t<type>::operator [] (unsigned int offset) { return _ptr[offset % _size]; }

// IMPLEMENTATION(list2d_t<type>)

template <class type> list2d_t<type>::list2d_t() :
  _height(0), _width(0) { list_t<type>(); }

template <class type> list2d_t<type>::list2d_t(unsigned int __height, unsigned int __width) :
  _height(__height), _width(__width) {
  list_t<type>::init(_height * _width);
}

template <class type> list2d_t<type>::list2d_t(type *__ptr, unsigned int __height, unsigned int __width) :
  _height(__height), _width(__width) {
  list_t<type>::init(__ptr, __height*__width);
}

template <class type> bool list2d_t<type>::init(unsigned int __height, unsigned int __width) {
  _height = __height; _width = __width;
  return list_t<type>::init(_height*_width);
}

template <class type> bool list2d_t<type>::init(type *__ptr, unsigned int __height, unsigned int __width) {
  _height = __height; _width = __width;
  return list_t<type>::init(__ptr, _height*_width);
}

template <class type> list2d_t<type>::~list2d_t() { }

template <class type> unsigned int list2d_t<type>::height() const { return _height; }
template <class type> unsigned int list2d_t<type>::width() const { return _width; }

template <class type> const type list2d_t<type>::read(unsigned int x, unsigned int y) const
{
  x = (x % _height);
  y = (y % _width);

  return _ptr[ x + y * _width ];
}

template <class type> list_t<type> list2d_t<type>::operator [] (unsigned int offset) {
  list_t<type> borrowed_value( &_ptr[(offset % _height) * _width], _width );
  return borrowed_value;
}







_byte& _ptr::operator[](unsigned i) { return ((_byte*)this->ptr())[i % (this->size()+(this->size()==0))]; }
_byte _ptr::read(unsigned i) const { return ((_byte*)this->ptr())[i % (this->size()+(this->size()==0))]; }

//virtual function definitions required by class ptr
template<class type> void* ptr_t<type>::ptr() const { return __ptr; }
template<class type> unsigned int ptr_t<type>::size() const { return (unsigned int) ((unsigned(!asleep())<<1)-1)*_size; }

template<class type> bool ptr_t<type>::asleep() const { return (_size<0); } // not asleep, not the same thing as not awake.
template<class type> bool ptr_t<type>::awake() const { return (_size>0); }
template<class type> bool ptr_t<type>::alive() const { return awake() && (__ptr != 0); }
template<class type> bool ptr_t<type>::dreaming() const { return asleep() && (__ptr != 0); }

template<class type> type* ptr_t<type>::self() const { return (type*) __ptr; }

template<class type> locked_t<type> ptr_t<type>::lock() {	locked_t<type> that((type*)__ptr); return that; }

//constructor
template<class type> ptr_t<type>::ptr_t() { __ptr = 0; _size = 0; }

//dream forget smart pointer
template<class type> void ptr_t<type>::dream(void* that, unsigned __size) { if((_size==0)&&(__size>0)) { __ptr = that; _size = -int(__size); } }
template<class type> void ptr_t<type>::dream(locked_t<type> that) { dream((void*)(that.ptr()), sizeof(type)); }

template<class type> void ptr_t<type>::forget() { if( asleep() ) { __ptr = 0; _size = 0; } }

//wake sleep smart pointer
template<class type> void ptr_t<type>::wake() { if(_size==0) { __ptr = ((void*) new type); _size = (int)sizeof(type); } }
template<class type> void ptr_t<type>::sleep() { if( awake() ) { delete ((type*) __ptr); __ptr = 0; _size = 0; } }

//destructor
template<class type> ptr_t<type>::~ptr_t() { sleep(); forget(); }

//you might get a segmentation fault.

//constructor
template<class type> array_t<type>::array_t() {  this->dream((type*)0,0); _count = 0; }
template<class type> list_t<type> array_t<type>::lock() { list_t<type> that(this->ptr_t<type>::self(), count()); return that; }

template<class type> bool array_t<type>::asleep() const { return (_count<0); } // not asleep, not the same thing as not awake.
template<class type> bool array_t<type>::awake() const { return (_count>0); }
template<class type> bool array_t<type>::alive() const { return awake() && (this->ptr() != 0); }
template<class type> bool array_t<type>::dreaming() const { return asleep() && (this->ptr() != 0); }

template<class type> void array_t<type>::wake(unsigned int __count) 
{
	if( (this->ptr() == 0) && (this->size() == 0) && (_count == 0) && (__count > 0) ) {	
		int _size = sizeof(type)*__count;
		_byte* buffer = new _byte[_size];
		this->dream((type*) buffer, _size);
		_count = __count;
	}
}

template<class type> void array_t<type>::sleep() 
{
	if( awake() ) {
		delete (_byte*) this->ptr();
		this->dream(0,0);
		_count = 0;
	}
}

template<class type> void array_t<type>::dream(type* that, unsigned __count) 
{ 
	if((_count==0)&&(__count>0)) { 
		int _size = -int(sizeof(type) * __count); 
		_count = -int(__count);
		this->ptr_t<type>::dream((void*) that,_size);
	}
}

template<class type> void array_t<type>::forget() 
{
	if( dreaming() ) {
		_count = 0;
		this->dream(0,0);
	}
}

//destructor
template<class type> array_t<type>::~array_t() { sleep(); forget(); }

template<class type> type& array_t<type>::operator [] (unsigned int i) { return (this->ptr_t<type>::self())[i % (this->count()+(this->count()==0))]; }
template<class type> const type array_t<type>::read(unsigned int i) const { return (const type)(this->ptr_t<type>::self())[i % (this->count()+(this->count()==0))]; }
template<class type> unsigned array_t<type>::count() const { return (unsigned) (_count<<1)>>1; }


//constructor
template<class type> array2d_t<type>::array2d_t() {  this->ptr_t<type>::dream((void*)0,0); _height = 0; _width = 0; }
template<class type> list2d_t<type> array2d_t<type>::lock () { list2d_t that(this->ptr_t<type>::self(), height(), width() ); return that;}


template<class type> bool array2d_t<type>::asleep() const { return (_height<0); } // not asleep, not the same thing as not awake.
template<class type> bool array2d_t<type>::awake() const { return (_height>0); }
template<class type> bool array2d_t<type>::alive() const { return ptr_t<type>::awake() && (ptr_t<type>::ptr() != 0); }
template<class type> bool array2d_t<type>::dreaming() const { return ptr_t<type>::asleep() && (ptr_t<type>::ptr() != 0); }

template<class type> void array2d_t<type>::wake(unsigned height, unsigned width) 
{
	if( (ptr_t<type>::ptr() == 0) && (ptr_t<type>::size() == 0) && (_height*_width == 0) && (height*width > 0) ) {
		int _size = sizeof(type)*height*width;
		_byte* buffer = new _byte[_size];
		this->ptr_t<type>::dream((void*) buffer, _size);
		_height = height; _width = width;
	}
}

template<class type> void array2d_t<type>::sleep() 
{
	if( awake() ) {
		delete (_byte*) ptr_t<type>::ptr();
		this->ptr_t<type>::dream(0,0);
		_height = _width = 0;
	}
}

template<class type> void array2d_t<type>::dream(type* that, unsigned height, unsigned width) 
{ 
	if((_height*_width==0)&&(height*width>0)) { 
		_height = -height; 
		_width = width;
		this->ptr_t<type>::dream((void*) that,height*width);
	}
}

template<class type> void array2d_t<type>::forget() 
{
	if( dreaming() ) {
		_height = _width = 0;
		this->ptr_t<type>::dream(0,0);
	}
}

//destructor
template<class type> array2d_t<type>::~array2d_t() { sleep(); forget(); }

template<class type> array_t<type> array2d_t<type>::operator [] (unsigned int i)
{
	array_t<type> that;
	unsigned _size = sizeof(type) * _width;
	unsigned _offset = _size * (i % (_height * (1 - int((_height<0)<<1))));

	that.dream( &(this->ptr_t<type>::self())[_offset], _size );

	return that;
}
template<class type> const type array2d_t<type>::read(unsigned i, unsigned j) const {
 return ptr_t<type>::self()[(i%(_height+(_height==0))*_width) + (j%(_width+(_width==0)))];
}

template<class type> unsigned array2d_t<type>::count() const { return (unsigned int) ((unsigned(!asleep())<<1)-1)*_width*_height; }
template<class type> unsigned array2d_t<type>::height() const { return (unsigned) (_height<<1)>>1; }
template<class type> unsigned array2d_t<type>::width() const {return (unsigned) _width; }


template<class type> bool __square<type>::asleep() const {return array2d_t<type>::asleep();}
template<class type> bool __square<type>::awake() const {return array2d_t<type>::awake();}
template<class type> bool __square<type>::alive() const {return array2d_t<type>::alive();}
template<class type> bool __square<type>::dreaming() const {return array2d_t<type>::dreaming();}

template<class type> void __square<type>::wake(unsigned n) {array2d_t<type>::wake(n,n);}
template<class type> void __square<type>::sleep() {array2d_t<type>::sleep();}
template<class type> void __square<type>::dream(type* that, unsigned n) {array2d_t<type>::dream(that,n,n);}
template<class type> void __square<type>::forget() {array2d_t<type>::forget();}

template<class type> array_t<type> __square<type>::operator [] (unsigned i) {return ((ptr_t<type>)*this)[i];}
template<class type> array_t<const type> __square<type>::read(unsigned i) const {
	array_t<const type> that;
	that.dream((ptr_t<type>(*this))[i],array2d_t<type>::width());
	return that;
}

template<class type> const type __square<type>::read (unsigned int i, unsigned j) const {return array2d_t<type>::read(i,j);}

template<class type> unsigned __square<type>::count() const { return array2d_t<type>::count(); }
template<class type> unsigned __square<type>::width() const { return array2d_t<type>::width(); }
template<class type> unsigned __square<type>::height() const { return array2d_t<type>::height(); }



template<class type> bool __row<type>::asleep() const {return ((array2d_t<type>)*this).asleep();}
template<class type> bool __row<type>::awake() const {return ((array2d_t<type>)*this).awake();}
template<class type> bool __row<type>::alive() const {return ((array2d_t<type>)*this).alive();}
template<class type> bool __row<type>::dreaming() const {return ((array2d_t<type>)*this).dreaming();}

template<class type> void __row<type>::wake(unsigned n) {((array2d_t<type>)*this).wake(1,n);}
template<class type> void __row<type>::sleep() {((array2d_t<type>)*this).sleep();}
template<class type> void __row<type>::dream(type* that, unsigned n) {((array2d_t<type>)*this).dream(that,1,n);}
template<class type> void __row<type>::forget() {((array2d_t<type>)*this).forget();}

template<class type> type& __row<type>::operator [] (unsigned int i) {return ((array2d_t<type>)*this)[0][i];}
template<class type> type __row<type>::read (unsigned int i) const {return ((array2d_t<type>)*this).read(0,i);}
template<class type> unsigned __row<type>::count() const {((array2d_t<type>)*this).count();}
template<class type> unsigned __row<type>::width() const { return ((array2d_t<type>)*this).width(); }
template<class type> unsigned __row<type>::height() const { return ((array2d_t<type>)*this).height(); }


template<class type> bool __col<type>::asleep() const {return ((array2d_t<type>)*this).asleep();}
template<class type> bool __col<type>::awake() const {return ((array2d_t<type>)*this).awake();}
template<class type> bool __col<type>::alive() const {return ((array2d_t<type>)*this).alive();}
template<class type> bool __col<type>::dreaming() const {return ((array2d_t<type>)*this).dreaming();}

template<class type> void __col<type>::wake(unsigned n) {((array2d_t<type>)*this).wake(n,1);}
template<class type> void __col<type>::sleep() {((array2d_t<type>)*this).sleep();}
template<class type> void __col<type>::dream(type* that, unsigned n) {((array2d_t<type>)*this).dream(that,n,1);}
template<class type> void __col<type>::forget() {((array2d_t<type>)*this).forget();}

template<class type> type& __col<type>::operator [] (unsigned int i) {return ((array2d_t<type>)*this)[i][0];}
template<class type> const type __col<type>::read (unsigned int i) const {return ((array2d_t<type>)*this).read(i,0);}
template<class type> unsigned __col<type>::count() const {((array2d_t<type>)*this).count();}
template<class type> unsigned __col<type>::width() const { return ((array2d_t<type>)*this).width(); }
template<class type> unsigned __col<type>::height() const { return ((array2d_t<type>)*this).height(); }



template<class type> bool __cube<type>::asleep() const {return ((array2d_t<type>)*this).asleep();}
template<class type> bool __cube<type>::awake() const {return ((array2d_t<type>)*this).awake();}
template<class type> bool __cube<type>::alive() const {return ((array2d_t<type>)*this).alive();}
template<class type> bool __cube<type>::dreaming() const {return ((array2d_t<type>)*this).dreaming();}

template<class type> void __cube<type>::wake(unsigned n) {((array2d_t<type>)*this).wake(n,n*n);}
template<class type> void __cube<type>::sleep() {((array2d_t<type>)*this).sleep();}
template<class type> void __cube<type>::dream(type* that, unsigned n) {((array2d_t<type>)*this).dream(that,n,n*n);}
template<class type> void __cube<type>::forget() {((array2d_t<type>)*this).forget();}


template<class type> __square<type> __cube<type>::operator [] (unsigned int i) {return ((array2d_t<type>)*this)[i];}
template<class type> __square<const type> __cube<type>::read (unsigned int i) const {return ((array2d_t<type>)*this).read(i);}
template<class type> array_t<const type> __cube<type>::read (unsigned i, unsigned j) const {return ((array2d_t<type>)*this).read(i).read(j);}
template<class type> const type __cube<type>::read (unsigned i, unsigned j, unsigned k) const {return ((array2d_t<type>)*this).read(i).read(j).read(k);}
template<class type> unsigned __cube<type>::count() const {return ((array2d_t<type>)*this).height() * ((array2d_t<type>)*this).width();} // width is geometric term.
template<class type> unsigned __cube<type>::width() const { return ((array2d_t<type>)*this).height(); }
template<class type> unsigned __cube<type>::height() const { return ((array2d_t<type>)*this).height(); }


template<class type> void base_t<type>::op_push(const base_t<type> &that)
{
	if(_empty) {
		_stack.wake(that.count());
		for(unsigned i=0;i<that.count();i++){
			_stack[i]=that.read(i);
		}
		_empty = false;
	}
}


template<class type> void base_t<type>::op_pop(base_t<type> &that)
{
	if(!_empty)
	{
		that.forget();
		that.sleep();
		unsigned __count = _stack.count();
		that.wake(__count);
		for(unsigned i=0;i<__count;i++) {
			that[i]=_stack.read(i);
		}
		_stack.sleep();
		_empty = true;
	}
}

template<class type> void base_t<type>::op_peek(base_t<type> &borrower)
{
	if(!_empty){
		borrower.forget();
		borrower.sleep();

		borrower.dream( ((ptr_t<type>*)this)->self(), this->array_t<type>::count());
	}
}

template<class type> void base_t<type>::op_del(unsigned item)
{
	if( item < _stack.count() )
	{
		base_t<type> that;
		op_pop(that);
		_stack.wake(that.count()-1);

		unsigned _i=0;
		for(unsigned i=0;i<that.count();i++)
		{
			if(i != item){_stack[_i++] = that[i];}
		}
	}
}



template<class type> void base_t<type>::op_add(base_t<type> &v, base_t<type> w){
	__parallel_op_add<type>(
			((ptr_t<type> &) v).self(),
			((ptr_t<type>*)((void *) &w))->self(),
			v.array_t<type>::count()
	);
}


template<class type> void base_t<type>::op_sub(base_t<type> &v, base_t<type> w)
{
	__parallel_op_sub<type>(
			((ptr_t<type> &) v).self(),
			((ptr_t<type>*)((void *) &w))->self(),
			v.array_t<type>::count()
	);
}
template<class type> void base_t<type>::op_mul(base_t<type> &v, type n)
{
	__serial_op_mul<type>(
			((ptr_t<type> &) v).self(),
			n,
			v.array_t<type>::count()
	);
}

template<class type> void base_t<type>::op_div(base_t<type> &v, type n)
{
	__serial_op_div<type>(
			((ptr_t<type> &) v).self(),
			n,
			v.array_t<type>::count()
	);
}

template<class type> void base_t<type>::op_sphere3d(base_t<type> &that, type theta, type phi)
{
	if(_empty)
	{
		type _sin_theta = sin(theta);

		_stack.wake(3);
		_stack[0] = _sin_theta * sin(phi);
		_stack[1] = _sin_theta * cos(phi);
		_stack[2] = cos(theta);

		op_peek(that);
	}
}

template<class type> void base_t<type>::op_torus3d(base_t<type> &that, type rho, type theta, type phi)
{
	if(_empty)
	{
		type _cos_phi = cos(phi);
		type _cos_theta = cos(theta);
		type _sin_theta = sin(theta);
		type _one = (_one / _one);

		_stack.wake(3);
		_stack[0] = _cos_theta * (_one + rho * _cos_phi);
		_stack[1] = rho * sin(phi);
		_stack[2] = _sin_theta * (_one + rho * _cos_phi);

		op_peek(that);
	}
}



template<class type> void matrix_t<type>::op_push(const matrix_t<type> &that)
{
	if(_empty) {
		unsigned __height = that.height();
		unsigned __width = that.width();
		_stack.wake(__height, __width);
		for(unsigned i=0;i<__height;i++) for(unsigned j=0;j<__width;j++){
			_stack[i][j]=that.read(i,j);
		}
		_empty = false;
	}
}


template<class type> void matrix_t<type>::op_pop(matrix_t<type> &that)
{
	if(!_empty)
	{
		that.forget();
		that.sleep();

		unsigned __height = _stack.height();
		unsigned __width = _stack.width();
		
		that.wake(__height, __width);
		for(unsigned i=0;i<__height;i++) for(unsigned j=0;j<__width;j++) {
			that[i][j]=_stack.read(i,j);
		}
		_stack.sleep();
		_empty = true;
	}
}

template<class type> void matrix_t<type>::op_peek(matrix_t<type> &borrower)
{
	if(!_empty){
		borrower.forget();
		borrower.sleep();

		borrower.dream( ((ptr_t<type>*)this)->self(), this->array2d_t<type>::height(), this->array2d_t<type>::height() );
	}
}



template<class type> void matrix_t<type>::op_delrow(unsigned row)
{
	matrix_t<type> that;

	unsigned __height = _stack.height();
	unsigned __width = _stack.width();

	op_pop(that);
	_stack.wake(__height-1, __width);
	unsigned _i=0;
	for(unsigned i=0;i<__height;i++) 
		for(unsigned j=0;j<__width;j++) {
			if(_i!=row){_stack[_i++][j] = that.read(i,j);}
		}
}

template<class type> void matrix_t<type>::op_delcol(unsigned col)
{
	matrix_t<type> that;

	unsigned __height = _stack.height();
	unsigned __width = _stack.width();

	op_pop(that);
	_stack.wake(__height, __width-1);
	for(unsigned i=0;i<__height;i++)
	{
		unsigned _j=0;
		for(unsigned j=0;j<__width;j++) {
			if(_j!=col){_stack[i][_j++] = that.read(i,j);}
		}
	}
}

template<class type> void matrix_t<type>::op_delcross(unsigned row, unsigned col)
{
	matrix_t<type> that;

	unsigned __height = _stack.height();
	unsigned __width = _stack.width();

	op_pop(that);
	_stack.wake(__height-1, __width-1);
	unsigned _i=0;
	for(unsigned i=0;i<__height;i++)
	{
		unsigned _j=0;
		for(unsigned j=0;j<__width;j++) {
			if( !((_i==row)||(_j==col)) ){_stack[_i++][_j++] = that.read(i,j);}
		}
	}
}

template<class type> void matrix_t<type>::op_minor(type &result, unsigned row, unsigned col) {
	matrix_t<type> __stack;
	op_pop(__stack);

	op_delcross(row,col);
	op_det(result);
	op_push(__stack);
}

template<class type> void matrix_t<type>::op_cofactor(type &result, unsigned row, unsigned col) {
	op_minor(result, row, col);
	result *= -1 * ((((row + col) % 2)<<1)-1);
}



template<class type> void matrix_t<type>::op_cofactor()
{
	matrix_t<type> that;
	matrix_t<type> __stack;
	that.wake(_stack.height(), _stack.width());
	for(unsigned i=0; i<that.height(); i++)
		for(unsigned j=0; j<that.width(); j++)
		{
			type cof;
			op_cofactor(cof, i, j);
			that[i][j] = cof;
		}

	op_pop(__stack);
	__stack.sleep();
	__stack.forget();
	op_push(that);
}

template<class type> void matrix_t<type>::op_adjoint()
{
	op_cofactor();
	op_transpose();
}


template<class type> void matrix_t<type>::op_inv()
{
	type det;
	op_det(det);
	op_adjoint();
	base_t<type>(_stack) /= det;
}


// *** //// *** //
// *** //// *** //
// *** //// *** //

// *** //// *** //
// *** //// *** //
// *** //// *** //

// *** //// *** //
// *** //// *** //
// *** //// *** //


// *** //// *** //
// *** //// *** //
// *** //// *** //






template<class type> void matrix_t<type>::op_add(matrix_t<type> &v, matrix_t<type> w){
	__parallel_op_add<type>(
			((ptr_t<type> &) v).self(),
			((ptr_t<type>*)((void *) &w))->self(),
			v.array_t<type>::count()
	);
}


template<class type> void matrix_t<type>::op_sub(matrix_t<type> &v, matrix_t<type> w)
{
	__parallel_op_sub<type>(
			((ptr_t<type> &) v).self(),
			((ptr_t<type>*)((void *) &w))->self(),
			v.array_t<type>::count()
	);
}
template<class type> void matrix_t<type>::op_mul(matrix_t<type> &v, type n)
{
	__serial_op_mul<type>(
			((ptr_t<type> &) v).self(),
			n,
			v.array_t<type>::count()
	);
}

template<class type> void matrix_t<type>::op_div(matrix_t<type> &v, type n)
{
	__serial_op_div<type>(
			((ptr_t<type> &) v).self(),
			n,
			v.array_t<type>::count()
	);
}

template<class type> void matrix_t<type>::op_mul(matrix_t<type> &v, matrix_t<type> w){
	matrix_t<type> u;

	unsigned _v_height = v.height();
	unsigned _w_width = w.width();

	u.wake( _v_height, _w_width ); // v m x n0 matrix, w n1 x p matrix;

	unsigned _v_width = v.width();
	unsigned _w_height = w.height(); // assume orthogonal space with null displacement

	unsigned _loop_bound = (_v_width > _w_height) ? _v_width : _w_height; // max(n0,n1)

	for(unsigned i=0; i < _v_width; i++)
		for(unsigned j=0;j<_w_height; j++) 
		{
			u[i][j] -= u[i][j];
			for(unsigned k=0; k<_loop_bound; k++) {
				type item1, item2; item1 -= item1; item2 -= item2;
				if( k<v.width() ){ item1 = v[i][k]; } else { goto _zero_detected__; }
				if( k<w.height() ){ item2 = w[k][j]; } else { goto _zero_detected__; }
				{
					type _product = (item1 * item2);
					u[i][j] += _product;
				} _zero_detected__: ; // skip the multiplication operation and the overwrite addition.
			} // k
		} //i, j

	if( !_empty ){
		matrix_t<type> _y; op_pop(_y);
	}

	op_push(u);
}

template<class type> void matrix_t<type>::op_det(type &result) const {
	result -= result;

	unsigned _height = array2d_t<type>::height();
	unsigned _width = array2d_t<type>::width();

	if( _height == _width ){
		type _determinant = result;
		type _product = result;

			for(unsigned int i=0;i<_width;i++){
			for(unsigned int j=0;j<_width;j++) {
				_product = this->read((i+j) % _width,(i+j) % _width);
				for(unsigned int k=1;k<_width;k++)
				{
					_product *= this->read((i+j+k) % _width,(i+j) % _width);
				}
				_determinant += _product;
			}

			for(unsigned int j=0;j<_width;j++) {
				_product = this->read((i+j) % _width,(-i-j) % _width);
				for(unsigned int k=1;k<_width;k++)
				{
					_product *= this->read((i+j+k) % _width,(-i-j) % _width);
				}
				_determinant -= _product;
			}
		}

		result = _determinant;
	}
};

template <class type> void matrix_t<type>::op_ext(__col<type> f, __row<type> g)
{
	matrix_t<type> u;
	unsigned _f_count = f.count();
	unsigned _g_count = g.count();

	u.wake(f.count(), g.count());

	for(unsigned i=0;i<_f_count;i++) for(unsigned j=0;j<_g_count;j++) {
		u[i][j] = f.read(i) * g.read(j);
	}

	if( !_empty ){
		matrix_t<type> _y; op_pop(_y);
	} // call dtor _y with popped value;

	op_push(u);
}

template <class type> void matrix_t<type>::op_dot(__row<type> f, __col<type> g, type &result )
{
	matrix_t<type> u;
	unsigned _f_count = f.count();
	unsigned _g_count = g.count();

	result -= result;

	for(unsigned i=0;i<_f_count;i++) for(unsigned j=0;j<_g_count;j++) {
		result += f.read(i) * g.read(j);
	}
}

template<class type> void matrix_t<type>::op_transpose() {
	matrix_t _transpose;

	unsigned __height = array2d_t<type>::height();
	unsigned __width = array2d_t<type>::width();
	_transpose.wake(__width, __height);

	for(unsigned i=0; i<__width; i++) for(unsigned j = 0; j<__height; j++) {
		_transpose[i][j] = matrix_t<type>::read(j,i);
	}

	// use memory safe return in matrix_t for transpose.

	if( !_empty ){
		matrix_t<type> _y; op_pop(_y);
	} // call dtor _y with popped value;

	op_push(_transpose);
}

template<class type> void matrix_t<type>::op_transform(base_t<type> &bin, base_t<type> &bout) 
{

	unsigned _height = this->height();
	unsigned _width = this->width();

	if(bin.count() == _width)
	{
		bout.op_pop(bout);
		bout.sleep();
		bout.forget();

		bout.wake(_height);
		for(unsigned j=0;j<_height; j++)
		{
			bout[j] -= bout.read(j);
			for(unsigned i=0;i<_width; i++)
			{
				bout[j] += (this->read(i,j) * bin.read(i));
			}
		}

		bout.op_push(bout);
	}
}

template<class type> void matrix_t<type>::op_spinor3x3d(matrix_t<type> &that, type theta, type phi, type psi)
{
	that.op_pop(that);
	that.sleep();
	that.forget();

	type _cis_theta[2] = {cos(theta), sin(theta)};
	type _cis_phi[2] = {cos(phi), sin(phi)};
	type _cis_psi[2] = {cos(psi), sin(psi)};


	matrix_t<type> epsilon;
	epsilon.wake(3,3);

	epsilon[0][0] = _cis_theta[1] * _cis_phi[0];
	epsilon[0][1] = _cis_theta[1] * _cis_phi[1];
	epsilon[0][2] = _cis_theta[0];

	epsilon[1][0] = _cis_theta[0] * _cis_phi[0];
	epsilon[1][1] = _cis_theta[0] * _cis_phi[1];
	epsilon[1][2] = - _cis_theta[1];

	epsilon[2][0] = - _cis_phi[1];
	epsilon[2][1] = _cis_phi[0];
	epsilon[2][0] = 0;

	that.wake(3,3);

	for(unsigned i=0;i<3;i++){
		that[0][i] = epsilon[0][i];
		that[1][i] = _cis_psi[0] * epsilon[1][i] + _cis_psi[1] * epsilon[2][i];
		that[2][i] = _cis_psi[1] * epsilon[1][i] - _cis_psi[0] * epsilon[2][i];
	}

	that.op_push(that);
	epsilon.sleep();
}

}; // namespace ptr
#include "objects.manifest"