#include "product.h"
#include <ostream>
#include <string>
#include <set>
#ifndef MOVIE_H
#define MOVIE_H

class Movie:public Product{
  public:
    Movie(std::string name,double price,int num, std::string genre,std::string rating);
    ~Movie();
    std::set<std::string> keywords() const;
    std::string displayString() const;
    void dump(std::ostream& os) const;
  private:
    std::string genre_;
    std::string rating_;
};
#endif