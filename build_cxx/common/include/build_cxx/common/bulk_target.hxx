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

#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "build_cxx/common/abstract_target.hxx"
#include "build_cxx/common/location.hxx"
#include "build_cxx/common/macros.h"
#include "build_cxx/common/target_trait.hxx"

namespace build_cxx::common {

struct project;

struct BUILD_CXX_DLL_EXPORT bulk_target {
  explicit bulk_target(location const *const aLoc, bool const aInclude_in_all,
                       std::string_view const aName,
                       std::string_view const *const aRaw_deps,
                       std::size_t const aNum_deps) noexcept;

  virtual ~bulk_target() = default;

  virtual void build_bulk_target_tree() = 0;

  void add_implied_target(std::unique_ptr<abstract_target> &&target);

  // -=-=-=-=-=-=-=-=-=-=-=-=-=-=-
  // "private":
  // -=-=-=-=-=-=-=-=-=-=-=-=-=-=-

  [[nodiscard]] std::vector<std::unique_ptr<abstract_target>> const &
  get_bulk_target_tree_list() const noexcept;

  // TODO getters, (setters?!), etc.:
  bulk_target *next{nullptr}; // non owned

  // -=-=-=-=-=-=-=-=-=-=-=-=-=-=-
  // "public":
  // -=-=-=-=-=-=-=-=-=-=-=-=-=-=-

  // TODO 1. extract those into some common base class (shared with
  //         `abstract_target`)
  //      2. private & getters, (setters?!), etc.:
  project const *parent_project{nullptr}; // non owned
  location const *loc;                    // non owned
  bool include_in_all;
  std::string_view name;
  std::string_view const *raw_deps; // non owned
  std::size_t num_deps;
  // traits associated with this target - public are recursively passed down to
  // its consumers, private not. They should be "consumed" during `recipe(...)`
  // execution.
  std::vector<target_trait> public_traits, private_traits;

private:
  std::vector<std::unique_ptr<abstract_target>> implied_targets;

private:
  bulk_target(bulk_target const &) = delete;
  bulk_target &operator=(bulk_target const &) = delete;
  bulk_target(bulk_target &&) = delete;
  bulk_target &operator=(bulk_target &&) = delete;
};

} // namespace build_cxx::common
