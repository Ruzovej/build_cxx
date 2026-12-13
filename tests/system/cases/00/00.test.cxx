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

// TODO well, ... this conceptually doesn't belong here - maybe put it to
// `exec_path_args` itself, or so ...
TEST_CASE("compile 'Hello world!'") {
  std::filesystem::path const src_dir{BUILD_CXX_TEST_ENV.build_cxx_repo_root +
                                      "/tests/system/cases/00/src_test"};

  REQUIRE(std::filesystem::exists(src_dir));

  auto const build_dir{src_dir / "build"};
  if (std::filesystem::exists(build_dir)) {
    std::filesystem::remove_all(build_dir);
  }
  std::filesystem::create_directories(build_dir);

  auto const bin_dir{src_dir / "bin"};
  if (std::filesystem::exists(bin_dir)) {
    std::filesystem::remove_all(bin_dir);
  }
  std::filesystem::create_directories(bin_dir);

  auto const compile_object_file =
      [&src_dir, &build_dir](std::string_view const src_file,
                             std::string_view const o_file, auto &&...flags) {
        auto const o_file_path{build_dir / o_file};

        exec_path_args::os_wrapper::exec_path_args gcc{
            std::string{BUILD_CXX_TEST_ENV.cc},
            "-MD", // generate dep files
            std::forward<decltype(flags)>(flags)...,
            "-c", // input:
            (src_dir / src_file).string(),
            "-o", // output:
            o_file_path.string()};

        REQUIRE_NOTHROW(gcc.finish());

        REQUIRE_EQ(gcc.read_stdout(true), "");
        REQUIRE_EQ(gcc.read_stderr(true), "");
        REQUIRE_EQ(gcc.get_return_code(), EXIT_SUCCESS);

        REQUIRE(std::filesystem::exists(o_file_path));

        return o_file_path;
      };

  // some useful article:
  // https://renenyffenegger.ch/notes/development/languages/C-C-plus-plus/GCC/create-libraries/index

  auto const so_path{bin_dir / "libtest.so"};
  {
    auto const so_o{
        compile_object_file("src_test_so.c", "src_test_so.o", "-fPIC")};

    exec_path_args::os_wrapper::exec_path_args gcc{
        std::string{BUILD_CXX_TEST_ENV.cc}, "-shared",
        // input:
        so_o.string(),
        "-o", // output:
        so_path.string()};

    REQUIRE_NOTHROW(gcc.finish());

    REQUIRE_EQ(gcc.read_stdout(true), "");
    REQUIRE_EQ(gcc.read_stderr(true), "");
    REQUIRE_EQ(gcc.get_return_code(), EXIT_SUCCESS);
  }
  REQUIRE(std::filesystem::exists(so_path));

  auto const a_path{build_dir / "libtest.a"};
  {
    auto const a_o{compile_object_file("src_test_a.c", "src_test_a.o")};

    // https://stackoverflow.com/a/2734727
    exec_path_args::os_wrapper::exec_path_args ar{
        std::string{BUILD_CXX_TEST_ENV.ar},
        // `r` = insert with replacement
        // `c` = create new archive
        // `s` = write an index
        "rcs",
        // output:
        a_path.string(),
        // input (probably determined from extension, internal file format,
        // ...):
        a_o.string()};

    REQUIRE_NOTHROW(ar.finish());

    REQUIRE_EQ(ar.read_stdout(true), "");
    REQUIRE_EQ(ar.read_stderr(true), "");
    REQUIRE_EQ(ar.get_return_code(), EXIT_SUCCESS);
  }
  REQUIRE(std::filesystem::exists(a_path));

  auto const exe_path{bin_dir / "hello"};
  {
    auto const exe_o{compile_object_file("src_test_exe.c", "src_test_exe.o")};
    exec_path_args::os_wrapper::exec_path_args gcc{
        std::string{BUILD_CXX_TEST_ENV.cc},
        "-o", // output:
        exe_path.string(),
        // inputs:
        exe_o.string(), so_path.string(), a_path.string()};

    REQUIRE_NOTHROW(gcc.finish());

    REQUIRE_EQ(gcc.read_stdout(true), "");
    REQUIRE_EQ(gcc.read_stderr(true), "");
    REQUIRE_EQ(gcc.get_return_code(), EXIT_SUCCESS);
  }
  REQUIRE(std::filesystem::exists(exe_path));

  // now, test that the compiled exe works as expected ...
  exec_path_args::os_wrapper::exec_path_args exe{exe_path.string()};
  REQUIRE_NOTHROW(exe.finish());
  REQUIRE_EQ(exe.read_stdout(true), "Hello, world! 50 10");
  REQUIRE_EQ(exe.read_stderr(true), "");
  REQUIRE_EQ(exe.get_return_code(), EXIT_SUCCESS);
}

} // namespace
