/*
  Copyright 2026 Lukáš Růžička

  This file is part of build_cxx.

  build_cxx is free software: you can redistribute it and/or modify it under the
  terms of the GNU Lesser General Public License as published by the Free
  Software Foundation, either version 3 of the License, or (at your option) any
  later version.

  build_cxx is distributed in the hope that it will be useful, but WITHOUT ANY
  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
  A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
  details.

  You should have received a copy of the GNU Lesser General Public License along
  with build_cxx. If not, see <https://www.gnu.org/licenses/>.
*/

#include "build_cxx/common/target_trait.hxx"

#include <doctest/doctest.h>

namespace build_cxx {
namespace {

TEST_CASE("common::target_trait") {
  SUBCASE("empty") {
    common::target_trait t{"empty"};

    REQUIRE_NE(std::get_if<std::monostate>(&t.value), nullptr);
  }

  SUBCASE("filesystem::path") {
    const std::filesystem::path path{"some/path"};

    common::target_trait t{"path", path};

    REQUIRE_NE(std::get_if<std::filesystem::path>(&t.value), nullptr);
    REQUIRE_EQ(std::get<std::filesystem::path>(t.value), path);
  }

  SUBCASE("std::string") {
    const std::string str{"some string"};

    common::target_trait t{"string", str};

    REQUIRE_NE(std::get_if<std::string>(&t.value), nullptr);
    REQUIRE_EQ(std::get<std::string>(t.value), str);
  }

  SUBCASE("long long") {
    static long long constexpr value{42};

    common::target_trait t{"value", value};

    REQUIRE_NE(std::get_if<long long>(&t.value), nullptr);
    REQUIRE_EQ(std::get<long long>(t.value), value);
  }

  SUBCASE("bool") {
    static bool constexpr value{true};

    common::target_trait t{"value", value};

    REQUIRE_NE(std::get_if<bool>(&t.value), nullptr);
    REQUIRE_EQ(std::get<bool>(t.value), value);
  }
}

} // namespace
} // namespace build_cxx
