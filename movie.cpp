#include "util.h"
#include "movie.h"
#include <sstream>

Movie::Movie(std::string name,double price,int num,std::string genre,std::string rating)
:Product("movie",name,price,num){
  genre_=genre;
  rating_=rating;

}
Movie::~Movie(){
  //needed? no, but just here for my logic
}
std::set<std::string> Movie::keywords() const{
  //convert the string to word for just name since we add full genre
  std::set<std::string> name=parseStringToWords(name_);
  
  std::set<std::string> combo;
  std::set<std::string>::iterator i;
  //
  for(i=name.begin(); i!=name.end(); i++){
    combo.insert(*i);
  }
  //should i do lower on genre? - yes
  combo.insert(convToLower(genre_));
  return combo;
}

std::string Movie::displayString() const{
  std::stringstream stream;
  stream<<name_<<"\n";
  stream<<"Genre: "<<genre_<< " Rating: "<< rating_<< "\n";
  stream<<price_<< " "<<qty_<< " left." <<"\n";
  return stream.str();
}
void Movie::dump(std::ostream& os) const{
  //do i run product dump?? - yes
  //output everything about product movie
  Product::dump(os); //ta mentioned to do prodcut dump
  os<<genre_<<std::endl;
  os<<rating_<<std::endl;
}