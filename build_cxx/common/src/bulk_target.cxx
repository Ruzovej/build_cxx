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

#include "build_cxx/common/bulk_target.hxx"

namespace build_cxx::common {

bulk_target::bulk_target(location const *const aLoc, bool const aInclude_in_all,
                         std::string_view const aName,
                         std::string_view const *const aRaw_deps,
                         std::size_t const aNum_deps) noexcept
    : loc{aLoc}, include_in_all{aInclude_in_all}, name{aName},
      raw_deps{aRaw_deps}, num_deps{aNum_deps} {
  // force 2 lines
}

void bulk_target::add_implied_target(
    std::unique_ptr<abstract_target> &&target) {
  target->parent_project = parent_project;
  implied_targets.emplace_back(std::move(target));
}

std::vector<std::unique_ptr<abstract_target>> const &
bulk_target::get_bulk_target_tree_list() const noexcept {
  return implied_targets;
}

} // namespace build_cxx::common
