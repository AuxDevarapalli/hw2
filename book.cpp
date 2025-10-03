#include "util.h"
#include "book.h"
#include <sstream>

Book::Book(std::string name,double price, int num,std::string isbn,std::string author)
:Product("book",name,price,num){
  isbn_=isbn;
  author_=author;


}
Book::~Book(){
  //is this needed? no but for me logic
}

std::set<std::string> Book::keywords() const{
  //convert to words 
  std::set<std::string> name=parseStringToWords(name_);
  std::set<std::string> authorP = parseStringToWords(author_);
  std::set<std::string> combo;
  std::set<std::string>::iterator i;
  //add each of the words in those sets to the keyword combo
  for (i=name.begin(); i!=name.end();i++){
    combo.insert(*i);
  }
  for(i=authorP.begin(); i!=authorP.end(); i++){
    combo.insert(*i);
  }
  //add full and dont seperate isbn
  combo.insert(isbn_);
  return combo;
}

std::string Book::displayString() const{
  std::stringstream stream;
  stream<< name_ << "\n";
  stream<< "Author: "<< author_ << " ISBN: " << isbn_ << "\n";
  stream << price_ << " " << qty_ << " left." << "\n";
  return stream.str();
}

void Book::dump(std::ostream& os) const{
  
  //do i call product dumP-yes
  //will output everything about the prodcut book
  Product::dump(os);
  os << isbn_ << std::endl;
  os << author_ << std::endl;

}