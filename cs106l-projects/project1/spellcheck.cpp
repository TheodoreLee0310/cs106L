#include "spellcheck.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <iterator>
#include <numeric>
#include <ranges>
#include <set>
#include <string>
#include <vector>
#include <locale>

template <typename Iterator, typename UnaryPred>
std::vector<Iterator> find_all(Iterator begin, Iterator end, UnaryPred pred);

Corpus tokenize(std::string& source) {
  /* TODO: 实现此函数 */
  auto temp =  find_all(source.begin(),source.end(),[](unsigned char c){
    return std::isspace(c);
  });
  Corpus tokens;
  std::transform(temp.begin(),temp.end()-1,temp.begin()+1,
  std::inserter(tokens,tokens.end()),[&source](auto it1,auto it2){
  return Token(source, it1, it2);});
  std::erase_if(tokens,[](const Token& s){
    return s.content.empty();
  });
  return tokens;
}

std::set<Misspelling> spellcheck(const Corpus& source, const Dictionary& dictionary) {
  /* TODO: 实现此函数 */
  auto view = std::ranges::views::filter(source, [&dictionary](const Token& s) {
      return !dictionary.contains(s.content);
  });
  std::set<Misspelling> temp; 
  std::transform(view.begin(),view.end(),std::inserter(temp,temp.end()),[&dictionary](const Token& a){
     auto view1 = std::ranges::views::filter(dictionary,[&a](const std::string& s){
          return levenshtein(s,a.content) == 1;
     });
     std::set<std::string> suggestions(view1.begin(),view1.end());

    return Misspelling{a,suggestions}; 
  });
  std::erase_if(temp,[](const Misspelling& s){
      return s.suggestions.empty();
  });
  return temp;
};

/* 辅助函数 */

#include "utils.cpp"