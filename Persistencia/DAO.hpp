#ifndef DAO_HPP
#define DAO_HPP

#include <memory>
#include <list>

namespace Persistencia {

template <typename T>
class DAO {

public:

    virtual ~DAO() = default;

    virtual std::unique_ptr<T> read(int id) = 0;

    virtual std::list<std::unique_ptr<T>> readList() = 0;

    virtual bool save(const T& objeto) = 0;

    virtual bool remove(int id) = 0;

    virtual bool update(int id, const T& objeto) = 0;

};

}

#endif