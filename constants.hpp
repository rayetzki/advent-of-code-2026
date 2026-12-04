#pragma once

#include <string_view>
#include <regex>

struct Chars {
    static constexpr char SPACE = ' ';
    static constexpr char COMMA = ',';
    static constexpr char COLON = ':';
    static constexpr char NEWLINE = '\n';
    static constexpr char HASH = '#';
    static constexpr std::string_view ARROW = "->";
    static constexpr char CROSS = 'x';
};

struct Regex {
  inline static const std::regex alphabet{
      R"([a-z])",
      std::regex_constants::ECMAScript | std::regex_constants::icase
  };
  inline static const std::regex space{R"(\s)"};
  inline static const std::regex newline{R"(\n)"};
  inline static const std::regex nums{R"([0-9]+)"};
  inline static const std::regex double_newline{R"(\n\n)"};
  inline static const std::regex separator{R"(,?\s|-|:\s?|\|)"};
};
