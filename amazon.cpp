#include <iostream>
#include <fstream>
#include <set>
#include <sstream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include "product.h"
#include "db_parser.h"
#include "product_parser.h"
#include "util.h"
#include "mydatastore.h"

using namespace std;
struct ProdNameSorter {
    bool operator()(Product* p1, Product* p2) {
        return (p1->getName() < p2->getName());
    }
};
void displayProducts(vector<Product*>& hits);

int main(int argc, char* argv[])
{
    if(argc < 2) {
        cerr << "Please specify a database file" << endl;
        return 1;
    }

    /****************
     * Declare your derived DataStore object here replacing
     *  DataStore type to your derived type
     ****************/
    myDataStore ds;



    // Instantiate the individual section and product parsers we want
    ProductSectionParser* productSectionParser = new ProductSectionParser;
    productSectionParser->addProductParser(new ProductBookParser);
    productSectionParser->addProductParser(new ProductClothingParser);
    productSectionParser->addProductParser(new ProductMovieParser);
    UserSectionParser* userSectionParser = new UserSectionParser;

    // Instantiate the parser
    DBParser parser;
    parser.addSectionParser("products", productSectionParser);
    parser.addSectionParser("users", userSectionParser);

    // Now parse the database to populate the DataStore
    if( parser.parse(argv[1], ds) ) {
        cerr << "Error parsing!" << endl;
        return 1;
    }

    cout << "=====================================" << endl;
    cout << "Menu: " << endl;
    cout << "  AND term term ...                  " << endl;
    cout << "  OR term term ...                   " << endl;
    cout << "  ADD username search_hit_number     " << endl;
    cout << "  VIEWCART username                  " << endl;
    cout << "  BUYCART username                   " << endl;
    cout << "  QUIT new_db_filename               " << endl;
    cout << "====================================" << endl;

    vector<Product*> hits;
    bool done = false;
    while(!done) {
        cout << "\nEnter command: " << endl;
        string line;
        getline(cin,line);
        stringstream ss(line);
        string cmd;
        if((ss >> cmd)) {
            if( cmd == "AND") {
                string term;
                vector<string> terms;
                while(ss >> term) {
                    term = convToLower(term);
                    terms.push_back(term);
                }
                hits = ds.search(terms, 0);
                displayProducts(hits);
            }
            else if ( cmd == "OR" ) {
                string term;
                vector<string> terms;
                while(ss >> term) {
                    term = convToLower(term);
                    terms.push_back(term);
                }
                hits = ds.search(terms, 1);
                displayProducts(hits);
            }
            else if ( cmd == "QUIT") {
                string filename;
                if(ss >> filename) {
                    ofstream ofile(filename.c_str());
                    ds.dump(ofile);
                    ofile.close();
                }
                done = true;
            }
	    /* Add support for other commands here */
            else if(cmd=="ADD"){
              int hitIndex=0;
              std::string username;
              //if no username, bad request
              if(!(ss>>username)){
                std::cout<<"Invalid request"<<std::endl;
              }
              else if(!(ss>>hitIndex)){
                std::cout<<"Invalid request"<<std::endl;
              }
              else{
              std::string lowUsername=convToLower(username);
              //check hitindex and hits
              int len=hits.size();
              if(hitIndex<1){
                std::cout<<"Invalid request"<<std::endl;
              }
              else if(len==0){
                std::cout<<"Invalid request"<<std::endl;
              }
              else if(hitIndex>len){
                std::cout<<"Invalid request"<<std::endl;
              }
              else{
                //if all good, proceed with cartAdder
                if(ds.cartAdder(lowUsername,hits[hitIndex-1])){
                }
                else{
                  std::cout<<"Invalid request"<<std::endl;
                }
                }
              }
            }
            else if (cmd=="VIEWCART"){
              //same as above, checking for username
              std::string username;
              if(!(ss>>username)){
                std::cout<<"Invalid username"<<std::endl;
                continue;
              }
              else{
                //if all good, call cartgetter
              std::vector<User*> allUsers = ds.usersGetter();
              //std::vector<Product*> allCart = ds.cartFinder();
              bool huh = false;
              std::size_t index=0;
              for(std::size_t i=0;i<allUsers.size();i++){
                std::string n=convToLower(allUsers[i]->getName());
                std::string lowU=convToLower(username);
                if(n==lowU){
                  huh=true;
                  index=i;
                }
              }
              std::vector<Product*> allCart=ds.cartFinder(index);
              //use boolean not counter
              if(!huh){
                //invalid request or username?
                std::cout<<"Invalid username"<<std::endl;
              }
              for(size_t z=0;z<allCart.size();z++){
                //note - starting at z=1 messed up, try printing z+1
                //z+1 counts since it does not actually change z
                std::cout<<"Item "<<z+1<<std::endl;
                std::cout<<allCart[z]->displayString()<<std::endl;
              }
              }
            }
            else if(cmd=="BUYCART"){
              //same idea as above
              std::string username;
              //std::vector<Product*> allCart=ds.cartFinder();
              if(!(ss>>username)){
                std::cout<<"Invalid username"<<std::endl;
            
              }
              else{
                //call to cartbuyer that takes care of everything (in mydatasotre)
                if(!(ds.cartBuyer(username))){
                  std::cout<<"Invalid username"<<std::endl;
                }
                
              }
              //fifo mean starting at 0? ask ta

              
            }



            else {
                cout << "Unknown command" << endl;
            }
        }

    }
    return 0;
}

void displayProducts(vector<Product*>& hits)
{
    int resultNo = 1;
    if (hits.begin() == hits.end()) {
    	cout << "No results found!" << endl;
    	return;
    }
    std::sort(hits.begin(), hits.end(), ProdNameSorter());
    for(vector<Product*>::iterator it = hits.begin(); it != hits.end(); ++it) {
        cout << "Hit " << setw(3) << resultNo << endl;
        cout << (*it)->displayString() << endl;
        cout << endl;
        resultNo++;
    }
}
