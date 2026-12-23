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

#include "build_cxx/common/abstract_target.hxx"

#include <cassert>

#include <unordered_set>

namespace build_cxx::common {

abstract_target::abstract_target(location const *const aLoc,
                                 bool const aInclude_in_all,
                                 std::string_view const aName,
                                 std::string_view const *const aRaw_deps,
                                 std::size_t const aNum_deps) noexcept
    : loc{aLoc}, include_in_all{aInclude_in_all}, name{aName},
      raw_deps{aRaw_deps}, num_deps{aNum_deps} {
  // force 2 lines
}

target_status abstract_target::get_worst_dep_status(
    std::vector<abstract_target const *> const &built_deps) const {
  auto worst_status{status};

  long long i{0};
  auto const n_deps{static_cast<long long>(built_deps.size())};

  while (!worst_status.certainly_needs_update() && i < n_deps) {
    worst_status.merge_with(built_deps[i++]->get_status());
  }

  return worst_status;
}

void abstract_target::run_recipe(
    std::vector<abstract_target const *> const &resolved_deps) {
  process_pub_traits_of_deps(resolved_deps);
  recipe(resolved_deps);
}

void abstract_target::process_pub_traits_of_deps(
    std::vector<abstract_target const *> const &resolved_deps) {
  for (auto const *dep : resolved_deps) {
    for (auto const &trait : dep->public_traits) {
      public_traits.push_back(trait);
    }
  }

  // check below is kind of nonsense ... e.g. linking an `*.so` from >= 2 `*.o`
  // files may inherit some "-I/some/include/path" from all of them, and be
  // valid!
  // TODO think this through again ... maybe just simply deduplicate them?!
  //#if !defined(NDEBUG)
  //  std::unordered_set<std::string_view> seen_traits;
  //
  //  for (auto const &trait : public_traits) {
  //    seen_traits.insert(trait.name);
  //  }
  //
  //  assert(seen_traits.size() == public_traits.size());
  //
  //  for (auto const &trait : private_traits) {
  //    seen_traits.insert(trait.name);
  //  }
  //
  //  assert(seen_traits.size() == (public_traits.size() +
  //  private_traits.size()));
  //#endif
}

} // namespace build_cxx::common
