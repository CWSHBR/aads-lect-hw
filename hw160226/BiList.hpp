#ifndef BILIST_HPP
#define BILIST_HPP

#include <cstddef>

template<class T>
struct BiList
{
  T val;
  BiList<T>* next;
  BiList<T>* prev;
};

template<class T>
bool empty(BiList<T>* f) noexcept
{
  return f->next == f;
}

template<class T>
BiList<T>* make()
{
  BiList<T>* f = new BiList<T>;
  f->next = f;
  f->prev = f;
  return f;
}

template<class T>
BiList<T>* add(BiList<T>* f, const T& d)
{
  BiList<T>* node = new BiList<T>;
  node->val = d;

  if (empty(f))
  {
    node->next = node;
    node->prev = node;
    f->next = node;
    f->prev = node;
    return f;
  }

  BiList<T>* first = f->next;
  BiList<T>* last = f->prev;

  node->next = first;
  node->prev = last;

  last->next = node;
  first->prev = node;

  f->next = node;
  return f;
}

template<class T>
BiList<T>* insert(BiList<T>* f, BiList<T>* p, const T& d)
{
  BiList<T>* node = new BiList<T>;
  node->val = d;

  if (empty(f))
  {
    node->next = node;
    node->prev = node;
    f->next = node;
    f->prev = node;
    return node;
  }

  if (p == f)
  {
    p = f->prev;
  }

  BiList<T>* after = p->next;

  node->prev = p;
  node->next = after;

  p->next = node;
  after->prev = node;

  if (p == f->prev)
  {
    f->prev = node;
  }

  return node;
}

template<class T>
BiList<T>* cut(BiList<T>* f) noexcept
{
  if (empty(f))
  {
    return f;
  }

  BiList<T>* first = f->next;
  BiList<T>* last = f->prev;

  if (first == last)
  {
    delete first;
    f->next = f;
    f->prev = f;
    return f;
  }

  BiList<T>* new_first = first->next;

  last->next = new_first;
  new_first->prev = last;

  f->next = new_first;

  delete first;
  return f;
}

template<class T>
BiList<T>* erase(BiList<T>* f, BiList<T>* p) noexcept
{
  if (empty(f))
  {
    return f;
  }

  if (p == f)
  {
    return cut(f);
  }

  BiList<T>* node = p->next;

  if (node == p)
  {
    delete node;
    f->next = f;
    f->prev = f;
    return f;
  }

  BiList<T>* after = node->next;

  p->next = after;
  after->prev = p;

  if (node == f->next)
  {
    f->next = after;
  }
  if (node == f->prev)
  {
    f->prev = p;
  }

  delete node;
  return f;
}

template<class T>
BiList<T>* clear(BiList<T>* f) noexcept
{
  while (!empty(f))
  {
    cut(f);
  }
  return f;
}

template<class T, class F>
F traverse(F fun, BiList<T>* f)
{
  if (empty(f))
  {
    return fun;
  }

  BiList<T>* start = f->next;
  BiList<T>* p = start;

  do
  {
    fun(p->val);
    p = p->next;
  } while (p != start);

  return fun;
}

template<class T>
BiList<T>* from_array(const T* a, size_t n)
{
  BiList<T>* f = make<T>();
  for (size_t i = 0; i < n; ++i)
  {
    insert(f, f->prev, a[i]);
  }
  return f;
}

#endif //BILIST_HPP