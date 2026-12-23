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

#include "build_cxx/common/project.hxx"

namespace build_cxx::common {

project::project(std::string_view const aName, std::string_view const aVersion,
                 std::string_view const aRoot_file) noexcept
    : name{aName}, version{aVersion}, root_file{aRoot_file} {
  // force 2 lines
}

void project::add_target(abstract_target *const target) noexcept {
  if (first_at == nullptr) {
    first_at = last_at = target;
  } else {
    last_at->next = target;
    last_at = target;
  }
  target->parent_project = this;
}

void project::add_target(bulk_target *const target) noexcept {
  if (first_bt == nullptr) {
    first_bt = last_bt = target;
  } else {
    last_bt->next = target;
    last_bt = target;
  }
  target->parent_project = this;
}

} // namespace build_cxx::common
