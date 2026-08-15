

#ifndef __ops_h

template <class t> class op_stack {
protected:
  static bool _empty;
  static t _stack;

  virtual void op_push(const t &)=0;
  virtual void op_pop(t &)=0;
  virtual void op_peek(t &)=0;
public:
  bool empty() const;
  bool push(const t &);
  bool pop(t &);
  bool peek(t &) const;
};


template <class t> class __op_cmp_ref {
protected:
  virtual bool op_eq(const t &, const t &) = 0;
public:
  bool operator == (const t &);
  bool operator != (const t &);
};

template <class t> class __op_order_ref : public __op_cmp_ref<t> {
protected:
  virtual bool op_lt(const t &, const t &) = 0;
  virtual bool op_gt(const t &, const t &) = 0;
public:
  bool operator < (const t &);
  bool operator <= (const t &);
  bool operator > (const t &);
  bool operator >= (const t &);
};

template <class t> class __op_cmp_stack : public op_stack<t> {
protected:
  virtual bool op_eq(t, t) = 0;
public:
  bool operator == (t);
  bool operator != (t);
};

template <class t> class __op_order_stack : public __op_cmp_stack<t> {
protected:
  virtual bool op_lt(t, t) = 0;  
  virtual bool op_gt(t, t) = 0;
public:
  bool operator < (t);   // Headline operation
  bool operator >= (t);  // and the logical negation
  bool operator > (t);  // Headline operator
  bool operator <= (t); // and the logical negation
};



template <class t0, class t1> class __op_add_ref : public op_stack<t0> {
protected:
  virtual void op_add(t0 &, const t1 &) = 0;
  using op_stack<t0>::_stack;

public:
  t0 operator+(const t1 &) const;
  t0 &operator+=(const t1 &);
};

template <class t0, class t1> class __op_sub_ref : public op_stack<t0> {
protected:
  virtual void op_sub(t0 &, const t1 &) = 0;
  using op_stack<t0>::_stack;

public:
  t0 operator-(const t1 &) const;
  t0 &operator-=(const t1 &);
};

template <class t0, class t1> class __op_mul_ref : public op_stack<t0> {
protected:
  virtual void op_mul(t0 &, const t1 &) = 0;
  using op_stack<t0>::_stack;

public:
  t0 operator*(const t1 &) const;
  t0 &operator*=(const t1 &);
};

template <class t0, class t1> class __op_div_ref : public op_stack<t0> {
protected:
  virtual void op_div(t0 &, const t1 &) = 0;
  using op_stack<t0>::_stack;

public:
  t0 operator/(const t1 &) const;
  t0 &operator/=(const t1 &);
};

template <class t0, class t1> class __op_add_stack : public op_stack<t0> {
protected:
  virtual void op_add(t0 &,t1) = 0;
  using op_stack<t0>::_stack;

public:
  t0 operator+(t1) const;
  t0 &operator+=(t1);
};

template <class t0, class t1> class __op_sub_stack : public op_stack<t0> {
protected:
  virtual void op_sub(t0 &,t1) = 0;
  using op_stack<t0>::_stack;

public:
  t0 operator-(t1) const;
  t0 &operator-=(t1);
};

template <class t0, class t1> class __op_mul_stack : public op_stack<t0> {
protected:
  virtual void op_mul(t0 &,t1) = 0;
  using op_stack<t0>::_stack;

public:
  t0 operator*(t1) const;
  t0 &operator*=(t1);
};

template <class t0, class t1> class __op_div_stack : public op_stack<t0> {
protected:
  virtual void op_div(t0 &,t1) = 0;
  using op_stack<t0>::_stack;

public:
  t0 operator/(t1) const;
  t0 &operator/=(t1);
};

template <class t> void __arithmetic_zero(t *there, unsigned int times);
template <class t> void __arithmetic_one(t *there, unsigned int times);

template <class t> t __serial_op_sum(const t *there, unsigned int times);

template <class t> void __serial_op_add(t *there, t value, unsigned int times);
template <class t> void __serial_op_sub(t *there, t value, unsigned int times);
template <class t> void __serial_op_mul(t *there, t value, unsigned int times);
template <class t> void __serial_op_div(t *there, t value, unsigned int times);

template <class t> void __parallel_op_add(t *there, const t *value, unsigned int times);
template <class t> void __parallel_op_sub(t *there, const t *value, unsigned int times);
template <class t> void __parallel_op_mul(t *there, const t *value, unsigned int times);
template <class t> void __parallel_op_div(t *there, const t *value, unsigned int times);

#define __ops_h

#endif
