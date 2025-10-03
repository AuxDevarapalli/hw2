#include "mydatastore.h"
#include "util.h"
#include <string>
#include <set>
#include <vector>
#include <iostream>

myDataStore::myDataStore(){

}
myDataStore::~myDataStore(){
  //this causing leak becuase i didnt delete
  for(size_t i=0; i<productsList_.size();i++){
    delete productsList_[i];
  }
  for(size_t z=0; z<usersList_.size();z++){
    delete usersList_[z];
  }
}
void myDataStore::addProduct(Product* prod){
  //simple, this just adds a product to the productlist
  productsList_.push_back(prod);
}
void myDataStore::addUser(User* userP){
  //adds user to user list
  usersList_.push_back(userP);
  //what if there is nothing in cart? make new cart???! yes make new cart so 
  //that tehre is guarantee - this was causing issue
  std::vector<Product*> c;
  cart_.push_back(c);
}
std::vector<Product*> myDataStore::search(std::vector<std::string>& terms,int type){
  //std::vector<string>& termsLower = convToLower(terms);

  //this is search function as it was talk in tasks
  std::vector<std::string> termsLower;
  std::set<Product*> answer;
  std::set<Product*> finalSet;
  int counter=0;
  //if nothing return nothing
  if (terms.empty()){
    std::vector<Product*> yes;
    return yes;
  }
  std::vector<Product*>::iterator i;
  std::vector<std::string>::iterator z;
  std::vector<std::string>::iterator x;
  //this iterates through, just makes it lowercase
  for(x=terms.begin(); x!=terms.end(); x++){
    std::string lowered = convToLower(*x);
    termsLower.push_back(lowered);
  }
  for(z=termsLower.begin(); z!=termsLower.end();z++){
    //so only has current one, clear so no buildup
    answer.clear();
    //this will check every product and its keywords for that term on outer loop
    for (i=productsList_.begin(); i!=productsList_.end();i++){
      //answer.clear() - move to outside tis for loop
      std::set<std::string> holder =(*i)->keywords();

      if(holder.find(*z)!=holder.end()){
        answer.insert(*i);
      }
    }
    //if we are at beginning ,need to intialize the first set. else continue with it
    if(counter==0){
      finalSet=answer;
    }
    //here wer do type 0 and 1 for intersection or union request
    else if(type==0){
      finalSet =setIntersection(finalSet,answer);
    }
    else if(type==1){
      finalSet=setUnion(finalSet,answer);
    }
    counter++;
  }
    std::vector<Product*> convertedSet;
    std::set<Product*>::iterator fin;
    //final set not vector so need to convert!
    for(fin=finalSet.begin();fin!=finalSet.end();fin++){
      convertedSet.push_back(*fin);
    }
    //counter++;
  
  return convertedSet;
}
void myDataStore::dump(std::ostream& ofile){
  //check requirements area for exact format
  ofile<< "<products>" << std::endl;
  std::vector<Product*>::iterator i;
  for(i=productsList_.begin(); i!=productsList_.end();i++){
    //use parenthesis? * might bemessin up
    (*i)->dump(ofile);
  }
  ofile<<"</products>"<<std::endl;
  ofile<<"<users>"<<std::endl;
  std::vector<User*>::iterator z;
  for(z=usersList_.begin();z!=usersList_.end();z++){
    //ofile<<*z.getName()<<std::endl;
    (*z)->dump(ofile);

  }
  ofile<<"</users>"<<std::endl;
}
//ask ta about this
//cartadder will add given product to that user cart
bool myDataStore::cartAdder(std::string lowerUser, Product* prod){
  if(prod==NULL){
    return false;
  }
  for(std::size_t i=0;i<usersList_.size(); i++){
    //find that user and then add the item to their cart
    if(convToLower(usersList_[i]->getName())==lowerUser){
      cart_[i].push_back(prod);

      return true;
    }
    else{
      //double check if logic order is correct
    }
  }
  //catch
  return false;
}
std::vector<User*> myDataStore::usersGetter(){
  //get userlist
  return usersList_;
}
std::vector<Product*> myDataStore::cartFinder(std::size_t x){
  //in the cart, this should find the specific cart in carts 
  return cart_[x];
}
bool myDataStore::cartBuyer(std::string username){
  //cartbuyer should 
  std::string low=convToLower(username);
  //for loop finding user
  for(size_t i=0;i<usersList_.size();i++){
    if(convToLower(usersList_[i]->getName())==low){
      //go through cart for user
      for(size_t z=0;z<cart_[i].size();z++){
        //note for [i][z] vs using just one of them, its cart of carts so do both
        //if purchase possible based on criteria below, go for it
        if((cart_[i][z]->getQty()>0)&&(usersList_[i]->getBalance()>=cart_[i][z]->getPrice())){
          cart_[i][z]->subtractQty(1);
          usersList_[i]->deductAmount(cart_[i][z]->getPrice());
          cart_[i].erase(cart_[i].begin()+z);
          //to reflect removal so logic doesnt fail(? - double check with TA)
          z--;
          //break;
        }
      
      }
      return true;
    }
  }
  return false;
}