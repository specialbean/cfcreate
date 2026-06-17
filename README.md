# cfcreate
Simple program that creates a directory and sol.cpp template based on a Codeforces problem URL.

cfcreate will create a directory in the format [CF][contest nr][problem letter]
In that directory it will create a sol.cpp

```
CF1234A
  └── sol.cpp
```

# Usage
cfcreate [URL]

```cfcreate codeforces.com/contest/1234/problem/A```


# Build

Program uses std::format, introduced in C++20

```g++ -std=c++20 -o cfcreate cfcreate.cpp```
