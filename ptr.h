

#ifndef __ptr_h

namespace ptr {

template <class type>
class locked_t {
protected:
  bool _local;
  type *_ptr;

  type *ptr(type*);
public:
  locked_t<type>();
  bool init(type *);
  locked_t<type>(type* );
  ~locked_t<type>();

  type* ptr() const; // {return _ptr;}

  locked_t<type> share() const;
};

template <class type>
class list_t : public locked_t<type> {
protected:
  using locked_t<type>::_local; //bool _local;
  using locked_t<type>::_ptr;  //type *_ptr;
  unsigned int _size;

public:
  list_t<type>();
  list_t<type>(unsigned int);
  list_t<type>(type*, unsigned int);
  bool init(unsigned int);
  bool init(type*, unsigned int);
  ~list_t<type>();

  unsigned int size() const;
  bool copy(const list_t &);
  const type read(unsigned int) const;
  type & operator [] (unsigned int);
};

template <class type>
class list2d_t : public list_t<type>
{
protected:
  using list_t<type>::_local; //bool _local;
  using list_t<type>::_ptr;   //type *_ptr;
  using list_t<type>::_size;  //unsigned int _size;
  unsigned int _height, _width;

  void transpose();

public:
  list2d_t<type>();
  list2d_t<type>(unsigned int, unsigned int);
  list2d_t<type>(type *, unsigned int, unsigned int);
  bool init(unsigned int, unsigned int);
  bool init(type *, unsigned int, unsigned int);
  ~list2d_t<type>();

  unsigned int height() const;
  unsigned int width() const;
  bool copy(const list2d_t &);
  const type read(unsigned int, unsigned int) const;
  list_t<type> operator [](unsigned int);

  list_t<type> read_col(unsigned int) const;
  list_t<type *> col(unsigned int);
};

typedef unsigned char _byte;

class _ptr { // idc anymore they're _bytes.
public:
  virtual void* ptr() const=0;
  virtual unsigned size() const=0;
  _byte &operator [] (unsigned);
  _byte read(unsigned) const;
};


template<class type__> // leave it with the template parameter setback.
class _smart {
public:
  virtual bool awake() const = 0;
  virtual bool asleep() const = 0;
  virtual bool alive() const = 0;
  virtual bool dreaming() const = 0;

  //virtual void wake()=0;
  virtual void sleep()=0;
  //virtual void dream(type__*)=0;
  virtual void forget()=0;
};

/* until about here */


template <class type>
class ptr_t : public _smart<void>, public _ptr {
  void* __ptr;
  int _size;

public:
  void* ptr() const;
  unsigned size() const;

  bool awake() const;
  bool asleep() const;
  bool alive() const;
  bool dreaming() const;

  void wake();

  void sleep();

  void dream(void*, unsigned);
  void dream(locked_t<type> that);
  
  void forget();

  ptr_t<type>();
  type* self() const;

  ~ptr_t<type>();


  locked_t<type> lock();
};


template <class type>
class array_t : public _smart<type>, ptr_t<type> {
  int _count;

public:
  array_t<type>();

  bool asleep() const;
  bool awake() const;
  bool alive() const;
  bool dreaming() const;

  void wake(unsigned);
  void sleep();
  void dream(type*, unsigned);
  void forget();

  ~array_t<type>();

  type & operator [] (unsigned int);
  const type read(unsigned int) const;
  unsigned count() const;

  list_t<type> lock();
};



class __dimension {
public:
  virtual unsigned count() const = 0;
  virtual unsigned height() const = 0;
  virtual unsigned width() const = 0;
};

template <class type>
class array2d_t : public ptr_t<type>, public _smart<type>, __dimension {

  // it inherited ptr_t<type> v. array_t<type> because 
  // we maintained the negative flag to indicate borrowed memory.
  // and that required a little bit of maneuvering that we wouldn't
  // have been able to do if we inherited just array_t<type> because
  // there's an arrangement of the memory units into a multi-dimensional
  // array here and then if you wanted to borrow the pointer into a
  // product sized type then obviously there's _byte[SIZE] for that.

  int _height; unsigned _width;

public:
  array2d_t<type>();

  bool asleep() const;
  bool awake() const;
  bool alive() const;
  bool dreaming() const;

  void wake(unsigned, unsigned);
  void sleep();
  void dream(type*, unsigned, unsigned);
  void forget();

  ~array2d_t<type>();

  array_t<type> operator [] (unsigned);
  const type read(unsigned, unsigned) const;

  array2d_t<type> transpose() const;

  unsigned count() const;
  unsigned height() const;
  unsigned width() const;

  list2d_t<type> lock();
};

template <class type>
class __square : public array2d_t<type> {

public:
  bool asleep() const;
  bool awake() const;
  bool alive() const;
  bool dreaming() const;

  void wake(unsigned);
  void sleep();
  void dream(type*, unsigned);
  void forget();

  array_t<type> operator [] (unsigned);
  array_t<const type> read(unsigned) const;
  const type read(unsigned, unsigned) const;
  unsigned count() const;
  unsigned height() const;
  unsigned width() const;  
};

template <class type>
class __row : public array2d_t<type> {

public:

  bool asleep() const;
  bool awake() const;
  bool alive() const;
  bool dreaming() const;

  void wake(unsigned);
  void sleep();
  void dream(type*, unsigned);
  void forget();


  type & operator [] (unsigned);
  type read(unsigned) const;
  unsigned count() const;
  unsigned height() const;
  unsigned width() const;
};

template <class type>
class __col : public array2d_t<type> {

public:

  bool asleep() const;
  bool awake() const;
  bool alive() const;
  bool dreaming() const;

  void wake(unsigned);
  void sleep();
  void dream(type*, unsigned);
  void forget();

  type & operator [] (unsigned);
  const type read(unsigned) const;
  unsigned count() const;
  unsigned height() const;
  unsigned width() const;
};



template <class type>
class __cube : public array2d_t<type> {

public:
  bool asleep() const;
  bool awake() const;
  bool alive() const;
  bool dreaming() const;

  void wake(unsigned);
  void sleep();
  void dream(type*, unsigned);
  void forget();


  __square<type> operator [] (unsigned);
  __square<const type> read(unsigned) const;
  array_t<const type> read(unsigned,unsigned) const;
  const type read(unsigned, unsigned, unsigned) const;

  unsigned count() const;
  unsigned height() const;
  unsigned width() const;

};


#include "ops.h"

template <class type>
class base_t :
public array_t<type>,
  __op_add_stack<base_t<type>, base_t<type>>,
  __op_sub_stack<base_t<type>, base_t<type>>,
  __op_mul_stack<base_t<type>, type>,
  __op_div_stack<base_t<type>, type> {
protected:
    using op_stack<base_t<type>>::_empty;
    using op_stack<base_t<type>>::_stack;
  public:
    void op_push(const base_t<type> &that);
    void op_pop(base_t<type> &);
    void op_peek(base_t<type> &);

    void op_del(unsigned);

    void op_add(base_t<type> &, base_t<type>);
    void op_sub(base_t<type> &, base_t<type>);
    void op_mul(base_t<type> &, type);
    void op_div(base_t<type> &, type);

    void op_sphere3d(base_t<type> &, type, type);
    void op_torus3d(base_t<type> &, type, type, type);
  };

template <class type>
class matrix_t :
public array2d_t<type>,
  __op_add_stack<matrix_t<type>, matrix_t<type>>,
  __op_sub_stack<matrix_t<type>, matrix_t<type>>,
  __op_mul_stack<matrix_t<type>, type>,
  __op_div_stack<matrix_t<type>, type>,

  __op_mul_stack<matrix_t<type>, matrix_t<type>>
  {
    using op_stack<base_t<type>>::_empty;
    using op_stack<base_t<type>>::_stack;
  public:

    operator base_t<type>();

    void op_push(const matrix_t<type> &that);
    void op_pop(matrix_t<type> &);
    void op_peek(matrix_t<type> &);

    void op_delrow(unsigned);
    void op_delcol(unsigned);
    void op_delcross(unsigned, unsigned);

    // p.35 Kuipers.
    void op_minor(type &, unsigned, unsigned);
    void op_cofactor(type &, unsigned, unsigned);

    void op_cofactor();
    void op_adjoint();

    // solves using method 1.
    void op_inv();

    void op_add(matrix_t<type> &, matrix_t<type>);
    void op_sub(matrix_t<type> &, matrix_t<type>);
    void op_mul(matrix_t<type> &, type);
    void op_div(matrix_t<type> &, type);

    void op_mul(matrix_t<type> &, matrix_t<type>);
    void op_ext(__col<type>, __row<type>);
    void op_dot(__row<type>, __col<type>, type &);
    void op_det(type &) const;
    void op_sum(type &) const;

    void op_transpose();
    void op_transform(base_t<type> &, base_t<type> &);

    void op_spinor3x3d(matrix_t<type> &, type, type, type);
  };

};




#define __ptr_h
#endif

