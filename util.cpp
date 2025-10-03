#include <iostream>
#include <sstream>
#include <cctype>
#include <algorithm>
#include "util.h"

using namespace std;
std::string convToLower(std::string src)
{
    std::transform(src.begin(), src.end(), src.begin(), ::tolower);
    return src;
}

/** Complete the code to convert a string containing a rawWord
    to a set of words based on the criteria given in the assignment **/
std::set<std::string> parseStringToWords(string rawWords)
{
  string lowered = convToLower(rawWords);
  std::set<std::string> words;

  //check first through the letters, if it is letter or digit,
  //add to current token word. if space/pucnt, check next spot and continue
  size_t rawLen=lowered.length();
  size_t i=0;
  while (i<rawLen){
    string word;
    //try ascii?
    //this will check to make sure the given word falls in the requirements i said above
    //and if it does, it will add that character to the word we are creating
    while (i<rawLen &&((lowered[i]>=97 && lowered[i] <=122)||(lowered[i]>=48 && lowered[i]<=57))){
      word+=lowered[i];
      i++;
    }
    //if not, we dont do anything but still increment for the length
    while(i<rawLen&& !((lowered[i]>=97 && lowered[i] <=122)||(lowered[i]>=48 && lowered[i]<=57))){
      i++;
    }
    //requirements say it must be atleast 2 long
    if(word.length()>=2){
      words.insert(word);
    }
  }
  return words;



}

/**************************************************
 * COMPLETED - You may use the following functions
 **************************************************/

// Used from http://stackoverflow.com/questions/216823/whats-the-best-way-to-trim-stdstring
// trim from start
std::string &ltrim(std::string &s) {
    s.erase(s.begin(), 
	    std::find_if(s.begin(), 
			 s.end(), 
			 std::not1(std::ptr_fun<int, int>(std::isspace))));
    return s;
}

// trim from end
std::string &rtrim(std::string &s) {
    s.erase(
	    std::find_if(s.rbegin(), 
			 s.rend(), 
			 std::not1(std::ptr_fun<int, int>(std::isspace))).base(), 
	    s.end());
    return s;
}

// trim from both ends
std::string &trim(std::string &s) {
    return ltrim(rtrim(s));
}
