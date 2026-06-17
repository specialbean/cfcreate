#include <cstdlib>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct CfLink {
    std::string prefix = "CF";
    std::string id;
    std::string lit;
};

std::vector<std::string_view> split(const char *s, char delim = '/') {
    std::vector<std::string_view> tokens;
    std::string_view sv(s);
    size_t start = 0, end;
    while ((end = sv.find(delim, start)) != std::string_view::npos) {
        tokens.push_back(sv.substr(start, end - start));
        start = end + 1;
    }
    tokens.push_back(sv.substr(start));
    return tokens;
}

void createFile() {
    std::ofstream file;
    file.open("sol.cpp");
    if (!file.is_open()) {
        std::cerr << "Failed to create file" << std::endl;
        std::exit(1);
    }
    file << R"(#include <bits/stdc++.h>
         
using namespace std; 

void solve() { 

}

int main() { 
    ios::sync_with_stdio(0); 
        cin.tie(0); 
        int t; 
        cin >> t; 
        while (t--) solve(); 
})";
    file.close();
}

void createCFDir(const CfLink &link) {
    std::string fileName =
        std::format("{}{}{}", link.prefix, link.id, link.lit);
    if (!fs::create_directory(fileName)) {
        std::cerr << "Directory already exists or could not be created: "
                  << fileName << '\n';
        std::exit(1);
    }
    fs::current_path(fileName);
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        std::cerr << "Usage: cfcreate [link]" << '\n';
        std::exit(1);
    }

    auto tokens{split(argv[1])};

    if (tokens.size() < 5) {
        std::cerr
            << "Invalid URL: expected [codeforces.com/contest/1234/problem/A]"
            << '\n';
        std::exit(1);
    }

    CfLink link{};

    link.id = std::string(tokens[2]);
    link.lit = std::string(tokens[4]);
    createCFDir(link);
    createFile();
}
