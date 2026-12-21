/*
 * Str32 / StrList32: a 4-byte stand-in for a QString (or QStringList) member of one of
 * VLE's record arrays.
 *
 * The vendor code reads those records both as typed structs and as word arrays
 * (fact_two_obj[i * 78 + k], RW(arr, stride, j, off)), with a 4-byte QString at the start
 * of the record. A Qt 6 QString is 24 bytes, so a typed struct would shift every later
 * field and break the word views. Str32 keeps the record layout of the 32-bit device
 * and keeps the text in a pool: the member holds only a pool index (0 = empty/null).
 *
 * Copying a Str32 copies the text (not the index), so struct assignment behaves as it did
 * with QString. A record that is cleared with memset just loses its index; the pool slot
 * stays reserved (a few hundred bytes at most per "new experiment").
 */
#ifndef VLE_STR32_H
#define VLE_STR32_H

#include <QString>
#include <QStringList>
#include <vector>

inline bool str32Null(const QString &v) { return v.isNull(); }
inline bool str32Null(const QStringList &v) { return v.isEmpty(); }

template <class T> struct Str32Pool {
    static std::vector<T> &items() { static std::vector<T> *v = new std::vector<T>(1); return *v; }   // never freed: records outlive static destruction
    static std::vector<int> &freeList() { static std::vector<int> *v = new std::vector<int>; return *v; }
    static int alloc() {
        if (!freeList().empty()) { int i = freeList().back(); freeList().pop_back(); items()[i] = T(); return i; }
        items().push_back(T());
        return int(items().size()) - 1;
    }
    static void release(int h) { if (h > 0) { items()[h] = T(); freeList().push_back(h); } }
};

template <class T> class Pooled32 {
public:
    Pooled32() : h(0) {}
    Pooled32(const Pooled32 &o) : h(0) { *this = o; }
    Pooled32(const T &v) : h(0) { *this = v; }
    ~Pooled32() { Str32Pool<T>::release(h); }
    Pooled32 &operator=(const Pooled32 &o) { return *this = o.get(); }
    Pooled32 &operator=(const T &v) {
        if (h == 0) {
            if (str32Null(v)) return *this;
            h = Str32Pool<T>::alloc();
        }
        Str32Pool<T>::items()[h] = v;
        return *this;
    }
    const T &get() const { static const T none; return h ? Str32Pool<T>::items()[h] : none; }
    T &ref() { if (h == 0) h = Str32Pool<T>::alloc(); return Str32Pool<T>::items()[h]; }
    operator const T &() const { return get(); }
    const T *operator->() const { return &get(); }
    void clear() { if (h) ref().clear(); }
    template <class V> void append(const V &v) { ref().append(v); }
    int count() const { return int(get().count()); }
    template <class I> const auto &operator[](I i) const { return get()[i]; }
    template <class I> auto &operator[](I i) { return ref()[i]; }
    T *operator->() { return &ref(); }
private:
    int h;   /* the only data member: 4 bytes */
};

typedef Pooled32<QString> Str32;
typedef Pooled32<QStringList> StrList32;

static_assert(sizeof(Str32) == 4, "Str32 must stay 4 bytes");

#endif
