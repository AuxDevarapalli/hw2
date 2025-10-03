#ifndef MYDATASTORE_H
#define MYDATASTORE_H
#include "datastore.h"

class myDataStore:public DataStore{
  public:
    myDataStore();
    ~myDataStore();
    void addProduct(Product* prod);
    void addUser(User* user);
    std::vector<Product*> search(std::vector<std::string>& terms,int type);
    void dump(std::ostream& ofile);
    bool cartAdder(std::string lowerUser,Product* prod);
    std::vector<User*> usersGetter();
    std::vector<Product*> cartFinder(std::size_t x);
    bool cartBuyer(std::string username);
  private:
    std::vector<Product*> productsList_;
    std::vector<User*> usersList_;
    //double chdck with TAi if i should use vector
    std::vector<std::vector<Product*>> cart_;
};
#endif