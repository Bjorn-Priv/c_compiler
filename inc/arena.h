#ifndef ARENA_H
#define ARENA_H
#include <deque>
#include <string>
#include <unordered_map>

class stringArena {
  std::deque<std::string> storage;
  std::unordered_map<std::string_view, std::string_view> map;
  
  public:
    stringArena() : storage(){
      map.reserve(4096);
    }  
  
    // Add a string to the arena, return a string_view pointing to it
    std::string_view add(std::string_view str) {
      // Optional maping for identifiers:
      auto it = map.find(str);
      if (it != map.end()) return it->second;

      storage.emplace_back(str);
      std::string_view object(storage.back());
      map[object] = object;
      return object;
    }
};
#endif