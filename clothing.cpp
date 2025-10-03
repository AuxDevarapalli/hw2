#include "util.h"
#include "clothing.h"
#include <sstream>
#include <set>
#include <string>

Clothing::Clothing(std::string name,double price, int num,std::string clothSize,std::string brandName)
:Product("clothing",name,price,num){
  clothingSize_=clothSize;
  brandName_=brandName;
}
Clothing::~Clothing(){
  //needed? no but keep for my logic
}
std::set<std::string> Clothing::keywords() const{
  //convert names to words
  std::set<std::string> name=parseStringToWords(name_);
  std::set<std::string> brandP=parseStringToWords(brandName_);
  std::set<std::string> combo;
  std::set<std::string>::iterator i;
  //2 loops, add each of the words on name and brandname to keywords combo
  for(i=name.begin();i!=name.end();i++){
    combo.insert(*i);
  }
  for(i=brandP.begin();i!=brandP.end();i++){
    combo.insert(*i);
  }
  return combo;
}
std::string Clothing::displayString() const{
  //displa string
  std::stringstream stream;
  stream<<name_<<"\n";
  stream<<"Size: "<<clothingSize_<< " Brand: " << brandName_<<"\n";
  stream<<price_<<" "<<qty_<<" left."<< "\n";
  return stream.str();
}
void Clothing::dump(std::ostream& os) const{
  //call product dump? -yes 
  //output everything about the product clothing
  Product::dump(os);
  os<< clothingSize_<<std::endl;
  os<<brandName_<<std::endl;
}
