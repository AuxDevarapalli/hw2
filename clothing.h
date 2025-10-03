#include "product.h"
#include <ostream>
#include <set>
#include <string>
#ifndef CLOTHING_H
#define CLOTHING_H


class Clothing:public Product{
  public:
    Clothing(std::string name, double price,int num,std::string clothSize,std::string brandName);
    ~Clothing();
    std::set<std::string> keywords() const;
    std::string displayString() const;
    void dump(std::ostream& os) const;
  private:
    std::string clothingSize_;
    std::string brandName_;
};
#endif