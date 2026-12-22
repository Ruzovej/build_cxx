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

#include <filesystem>
#include <fstream>
#include <iostream>

#include <build_cxx/client/core.hxx>
#include <build_cxx/client/debug_helper.hxx>
#include <build_cxx/common/location.hxx>

namespace {

void touch_file(std::filesystem::path const &p) {
  if (!std::filesystem::exists(p)) {
    auto const parent_path{p.parent_path()};
    if (!std::filesystem::exists(parent_path)) {
      std::filesystem::create_directories(parent_path);
    }
    std::ofstream ofs{p};
    ofs.close();
  } else {
    std::filesystem::last_write_time(
        p, std::filesystem::file_time_type::clock::now());
  }
}

auto const current_dir{
    std::filesystem::path{BUILD_CXX_CURRENT_LOCATION.filename}.parent_path()};

} // namespace

BUILD_CXX_PROJECT("DDD", "1.0.0");

BUILD_CXX_PHONY_TARGET("d1",
                       // deps:
                       "d2", "d3") {
  std::cout << "I'm happy :-) "
            << build_cxx::client::abstract_target_build_info(this,
                                                             resolved_deps)
            << '\n';
}

BUILD_CXX_BULK_TARGET("d_bulk") {
  std::vector<std::unique_ptr<build_cxx::common::abstract_target>> result; // awkward ...

  struct phony2 : build_cxx::common::phony_target {
    using build_cxx::common::phony_target::phony_target;

    void recipe(std::vector<build_cxx::common::abstract_target const *> const
                    &resolved_deps) const override {
      std::cout << "I'm happy (in phony2) :-) "
                << build_cxx::client::abstract_target_build_info(this,
                                                                 resolved_deps)
                << '\n';
    }
  };

  static std::string_view constexpr no_deps[]{};

  result.emplace_back(std::make_unique<phony2>(this->loc, this->include_in_all,
                                               "d2", no_deps, 0));
  result.back()->parent_project = this->parent_project; // awkward ...

  struct phony3 : build_cxx::common::phony_target {
    using build_cxx::common::phony_target::phony_target;

    void recipe(std::vector<build_cxx::common::abstract_target const *> const
                    &resolved_deps) const override {
      std::cout << "I'm happy (in phony3) :-) "
                << build_cxx::client::abstract_target_build_info(this,
                                                                 resolved_deps)
                << '\n';
    }
  };

  static std::string_view constexpr deps3[]{"build/libDDD.a",
                                            "build/libDDD.so"};

  result.emplace_back(std::make_unique<phony3>(this->loc, this->include_in_all,
                                               "d3", deps3, 2));
  result.back()->parent_project = this->parent_project; // awkward ...

  // TODO
  // - check that output of `$ build/build_cxx/driver/build_cxx_driver --input
  // build/tests/integration/lib04.so -- DDD::d1` is correct
  // - rework method `... get_bulk_target_tree()` to be more easy to use (e.g.
  // not having to define and return
  // `std::vector<std::unique_ptr<build_cxx::common::abstract_target>> result;`,
  // not having to manually specify project of added targets, ...)

  return result; // awkward ...
}

// very fake ...:

BUILD_CXX_FILE_TARGET("build/libDDD.a",
                      // deps:
                      "build/src/DDD.cxx.o") {
  std::cout << "I'm happy :-) "
            << build_cxx::client::abstract_target_build_info(this,
                                                             resolved_deps)
            << '\n';

  touch_file(current_dir / this->name);
}

BUILD_CXX_FILE_TARGET("build/libDDD.so",
                      // deps:
                      "build/src/DDD.cxx.o") {
  std::cout << "I'm happy :-) "
            << build_cxx::client::abstract_target_build_info(this,
                                                             resolved_deps)
            << '\n';

  touch_file(current_dir / this->name);
}

BUILD_CXX_HIDDEN_FILE_TARGET("build/src/DDD.cxx.o",
                             // deps:
                             "src/DDD.cxx") {
  std::cout << "I'm happy :-) "
            << build_cxx::client::abstract_target_build_info(this,
                                                             resolved_deps)
            << '\n';

  touch_file(current_dir / this->name);
}

// simulating local file:
BUILD_CXX_HIDDEN_READ_ONLY_FILE_TARGET("src/DDD.cxx",
                                       // deps:
                                       "include/DDD.hxx");

BUILD_CXX_HIDDEN_READ_ONLY_FILE_TARGET("include/DDD.hxx",
                                       // deps:
                                       "/usr/include/c++/11/string_view");

// simulating system file:
BUILD_CXX_HIDDEN_READ_ONLY_FILE_TARGET("/usr/include/c++/11/string_view");
