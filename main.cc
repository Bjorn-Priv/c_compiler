#include "inc/lexer.h"
#include "inc/arena.h"

void createPaths(std::vector<std::filesystem::path>& dirs) {
  #ifdef _WIN32
  const char* vs = std::getenv("VSINSTALLDIR");
  if (vs) {
    std::filesystem::path base = std::filesystem::path(vs) / "VC/Tools/MSVC";
    if (std::filesystem::exists(base)) {
      for (auto& p : std::filesystem::directory_iterator(base)) {
        if (p.is_directory())
          dirs.emplace_back(p.path() / "include");
      }
    }
  }

  const char* winSDK = std::getenv("WindowsSdkDir");
  if (winSDK) {
    std::filesystem::path base = std::filesystem::path(winSDK) / "Include";
    if (std::filesystem::exists(base)) {
      for (auto& p : std::filesystem::directory_iterator(base)) {
        if (p.is_directory())
          dirs.emplace_back(p.path() / "ucrt");
      }
    }
  }
  if (const char* env = std::getenv("INCLUDE")) {
    std::stringstream ss(env);
    std::string dir;
    while (std::getline(ss, dir, ';')) // Windows uses semicolons
      dirs.emplace_back(dir);
  }
  #elif __APPLE__
  if (std::filesystem::exists("/usr/include")) dirs.emplace_back("/usr/include");
  if (std::filesystem::exists("/usr/local/include")) dirs.emplace_back("/usr/local/include");
  if (std::filesystem::exists("/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include")) dirs.emplace_back("/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include");
  if (const char* env = std::getenv("CPATH")) {
    std::stringstream ss(env);
    std::string dir;
    while (std::getline(ss, dir, ':'))
      dirs.emplace_back(dir);
  }
  #else
  if (std::filesystem::exists("/usr/include")) dirs.emplace_back("/usr/include");
  if (std::filesystem::exists("/usr/local/include")) dirs.emplace_back("/usr/local/include");
  if (std::filesystem::exists("/usr/include/x86_64-linux-gnu")) dirs.emplace_back("/usr/include/x86_64-linux-gnu");

  if (const char* env = std::getenv("CPATH")) {
    std::stringstream ss(env);
    std::string dir;
    while (std::getline(ss, dir, ':'))
      dirs.emplace_back(dir);
  }
  #endif
}

int main (int argc, const char** argv) {
  if (argc < 2) {
    std::cerr << "no input file\n";
    return 1;
  }
  std::filesystem::path input = std::filesystem::absolute(argv[1]);
  stringArena temp;
  std::vector<std::filesystem::path> dirs;
  createPaths(dirs);

  std::string file = input.string();

  auto t0 = std::chrono::high_resolution_clock::now();
  //for (int i = 0; i < 1000; i++) //what is current file path need to find out how
  std::cerr << "before\n";
  Lexer test(file, dirs, temp);
  std::cerr << "after\n"; 
  auto t1 = std::chrono::high_resolution_clock::now();

  std::cerr << "Lexing: "
            << (std::chrono::duration<double, std::milli>(t1-t0).count())/1000
            << " ms\n";

  // for (Token i : test.getTokens())
  // {
  //   std::cerr << "kind: " << int(i.getToken()) << " lexeme: " << i.getLexeme() << "\n";
  // }
  

}