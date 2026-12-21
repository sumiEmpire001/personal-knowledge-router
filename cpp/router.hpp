#pragma once
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>
namespace pkr {
struct Rule { std::string category; std::vector<std::string> keywords; };
struct Result { std::size_t index; std::string category; std::size_t score; };
inline unsigned char lower_ascii(unsigned char c) { return c >= 'A' && c <= 'Z' ? static_cast<unsigned char>(c + 32) : c; }
inline std::size_t occurrences(const std::string& haystack, const std::string& needle) {
 if (needle.empty()) throw std::invalid_argument("empty keyword");
 std::size_t count=0, pos=0;
 while ((pos=haystack.find(needle,pos)) != std::string::npos) { ++count; pos += needle.size(); }
 return count;
}
inline std::string fold_ascii(const std::string& s) { std::string r=s; for (std::size_t i=0;i<r.size();++i) r[i]=static_cast<char>(lower_ascii(static_cast<unsigned char>(r[i]))); return r; }
inline std::vector<Result> route(const std::vector<std::string>& notes,const std::vector<Rule>& rules) {
 for (const auto& r:rules) { if(r.category.empty()) throw std::invalid_argument("empty category"); for(const auto& k:r.keywords) if(k.empty()) throw std::invalid_argument("empty keyword"); }
 std::vector<Result> out; out.reserve(notes.size());
 for(std::size_t i=0;i<notes.size();++i) {
  const std::string note=fold_ascii(notes[i]); std::size_t best=0, bestIndex=rules.size();
  for(std::size_t j=0;j<rules.size();++j) { std::size_t score=0; for(const auto& k:rules[j].keywords) score+=occurrences(note,fold_ascii(k)); if(score>best) {best=score;bestIndex=j;} }
  out.push_back({i,best?rules[bestIndex].category:"uncategorized",best});
 }
 return out;
}
}