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

#include <doctest/doctest.h>
#include <exec_path_args/exec_path_args.hxx>

#include "build_cxx/system_tests/test_env.hxx"

namespace {

TEST_CASE("correct folder is set, build_cxx_driver exists & is executable by "
          "current user") {
  REQUIRE_EQ(std::filesystem::current_path(),
             BUILD_CXX_TEST_ENV.build_cxx_repo_root);

  REQUIRE(std::filesystem::exists(BUILD_CXX_TEST_ENV.build_cxx_driver_path));

  REQUIRE(std::filesystem::is_regular_file(
      BUILD_CXX_TEST_ENV.build_cxx_driver_path));

  REQUIRE_EQ(std::filesystem::status(BUILD_CXX_TEST_ENV.build_cxx_driver_path)
                     .permissions() &
                 std::filesystem::perms::owner_exec,
             std::filesystem::perms::owner_exec);
}

TEST_CASE("gcc, g++, ld and ar are available") {
  SUBCASE("gcc") {
    exec_path_args::os_wrapper::exec_path_args gcc{
        std::string{BUILD_CXX_TEST_ENV.cc}, {"--version"}};

    REQUIRE_NOTHROW(gcc.finish());

    REQUIRE_EQ(gcc.get_return_code(), EXIT_SUCCESS);

    std::string_view c_stdout, c_stderr;
    REQUIRE_NOTHROW(c_stdout = gcc.read_stdout());
    REQUIRE_NOTHROW(c_stderr = gcc.read_stderr());

    // on my system ...:
    /*
    $ gcc --version
gcc (Ubuntu 11.4.0-1ubuntu1~22.04.4) 11.4.0
Copyright (C) 2021 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

    */
    // let's assume it wouldn't differ too much on other systems ...
    WARN_NE(c_stdout.find("gcc"), std::string_view::npos);
    WARN_NE(c_stdout.find("Copyright (C)"), std::string_view::npos);
    WARN_NE(
        c_stdout.find(
            "Free Software Foundation, Inc.\nThis is free software; see the "
            "source for copying conditions.  There is NO\nwarranty; not even "
            "for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.\n"),
        std::string_view::npos);

    REQUIRE(c_stderr.empty());
  }

  SUBCASE("g++") {
    exec_path_args::os_wrapper::exec_path_args gxx{
        std::string{BUILD_CXX_TEST_ENV.cxx}, {"--version"}};

    REQUIRE_NOTHROW(gxx.finish());

    REQUIRE_EQ(gxx.get_return_code(), EXIT_SUCCESS);

    std::string_view c_stdout, c_stderr;
    REQUIRE_NOTHROW(c_stdout = gxx.read_stdout());
    REQUIRE_NOTHROW(c_stderr = gxx.read_stderr());

    // on my system ...:
    /*
    $ g++ --version
g++ (Ubuntu 11.4.0-1ubuntu1~22.04.4) 11.4.0
Copyright (C) 2021 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

    */
    // let's assume it wouldn't differ too much on other systems ...
    WARN_NE(c_stdout.find("g++"), std::string_view::npos);
    WARN_NE(c_stdout.find("Copyright (C)"), std::string_view::npos);
    WARN_NE(
        c_stdout.find(
            "Free Software Foundation, Inc.\nThis is free software; see the "
            "source for copying conditions.  There is NO\nwarranty; not even "
            "for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.\n"),
        std::string_view::npos);

    REQUIRE(c_stderr.empty());
  }

  SUBCASE("ld") {
    exec_path_args::os_wrapper::exec_path_args ld{
        std::string{BUILD_CXX_TEST_ENV.ld}, {"--version"}};

    REQUIRE_NOTHROW(ld.finish());

    REQUIRE_EQ(ld.get_return_code(), EXIT_SUCCESS);

    std::string_view c_stdout, c_stderr;
    REQUIRE_NOTHROW(c_stdout = ld.read_stdout());
    REQUIRE_NOTHROW(c_stderr = ld.read_stderr());

    // on my system ...:
    /*
    $ ld --version
GNU ld (GNU Binutils for Ubuntu) 2.38
Copyright (C) 2022 Free Software Foundation, Inc.
This program is free software; you may redistribute it under the terms of
the GNU General Public License version 3 or (at your option) a later version.
This program has absolutely no warranty.
    */
    // let's assume it wouldn't differ too much on other systems ...
    WARN_NE(c_stdout.find("GNU ld (GNU Binutils"), std::string_view::npos);
    WARN_NE(c_stdout.find("Copyright (C)"), std::string_view::npos);
    WARN_NE(c_stdout.find(
                "Free Software Foundation, Inc.\nThis program is free "
                "software; you may redistribute it under the terms of\nthe GNU "
                "General Public License version 3 or (at your option) a later "
                "version.\nThis program has absolutely no warranty.\n"),
            std::string_view::npos);

    REQUIRE(c_stderr.empty());
  }

  SUBCASE("ar") {
    exec_path_args::os_wrapper::exec_path_args ar{
        std::string{BUILD_CXX_TEST_ENV.ar}, {"--version"}};

    REQUIRE_NOTHROW(ar.finish());

    REQUIRE_EQ(ar.get_return_code(), EXIT_SUCCESS);

    std::string_view c_stdout, c_stderr;
    REQUIRE_NOTHROW(c_stdout = ar.read_stdout());
    REQUIRE_NOTHROW(c_stderr = ar.read_stderr());

    // on my system ...:
    /*
    $ ar --version
GNU ar (GNU Binutils for Ubuntu) 2.38
Copyright (C) 2022 Free Software Foundation, Inc.
This program is free software; you may redistribute it under the terms of
the GNU General Public License version 3 or (at your option) any later version.
This program has absolutely no warranty.
    */
    // let's assume it wouldn't differ too much on other systems ...
    WARN_NE(c_stdout.find("GNU ar (GNU Binutils"), std::string_view::npos);
    WARN_NE(c_stdout.find("Copyright (C)"), std::string_view::npos);
    WARN_NE(
        c_stdout.find(
            "Free Software Foundation, Inc.\nThis program is free "
            "software; you may redistribute it under the terms of\nthe GNU "
            "General Public License version 3 or (at your option) any later "
            "version.\nThis program has absolutely no warranty.\n"),
        std::string_view::npos);

    REQUIRE(c_stderr.empty());
  }
}

} // namespace
