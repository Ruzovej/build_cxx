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
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <build_cxx/common/abstract_target.hxx>
#include <build_cxx/common/macros.h>
#include <build_cxx/common/project.hxx>

#include "build_cxx/driver/build_request.hxx"
#include "build_cxx/driver/build_result.hxx"
#include "build_cxx/driver/scheduler.hxx"

namespace build_cxx::driver {

// TODO
// - should be BUILD_CXX_DLL_HIDE, but then unit tests won't compile ...
// - this struct is getting quite big and multipurpose -> split it ...
struct BUILD_CXX_DLL_EXPORT processed_targets {
  // "loader" should ensure that projects are unique, and if same project is
  // required/loaded twice, it has exactly same version
  explicit processed_targets(scheduler &aSched) noexcept;

  // TODO hide as many as possible behind getters, setters, etc.:

  void process_project(common::project const *const proj);

  // TODO use later, or delete ...
  // not owning "keys", "values" (obviously) yes; targets implied by
  // user-defined ones (e.g. translation unit: `foo.cxx` -> `foo.o` may have
  // intermediate target `foo.cxx.pp` for preprocessed source):
  std::unordered_map<common::bulk_target const *,
                     std::vector<std::unique_ptr<common::abstract_target>>>
      intermediate_targets;

  // not owning any pointer(s):
  std::unordered_map<std::string_view, common::project const *>
      projects_by_name;

  // not owning any pointer(s):
  std::unordered_map<common::project const *,
                     std::vector<common::abstract_target *>>
      targets_by_project;

  // not owning any pointer(s):
  std::unordered_map<common::abstract_target const *, common::project const *>
      project_of_target;

  // not owning any pointer(s):
  std::unordered_map<std::string_view, common::abstract_target *>
      targets_by_resolved_name;

  // resolve as many deps as possible; returned value indicates whether all
  // processed was resolved:
  [[nodiscard]] bool resolve_deps_for_all();
  [[nodiscard]] bool resolve_deps_for(common::abstract_target const *const at);

  // TODO remove later ...
  [[nodiscard]] auto const &get_target_resolved_deps() const {
    return target_resolved_deps;
  }

  // TODO - methods for detecting cycles, etc.:
  // [[nodiscard]] bool
  // build_tree_valid_for(const common::abstract_target *const root) const;
  //
  // [[nodiscard]] bool whole_build_tree_valid() const;

  // TODO
  // - utilize `verbose` (= logging to `stderr`, etc., ... ?!):
  void build_target(std::string_view const tgt, bool const verbose = false);
  void build_target(common::abstract_target const *const tgt,
                    bool const verbose = false);
  void build_targets(std::vector<std::string_view> const &tgts,
                     bool const verbose = false);
  void build_targets(std::vector<common::abstract_target const *> &&tgts,
                     bool const verbose = false);
  void build_all(bool const verbose = false);

private:
  void finalize_and_register_abstract_target(common::project const *const proj,
                                             common::abstract_target *const at);
  void finalize_and_register_abstract_target(
      common::project const *const proj, common::bulk_target const *const bt,
      std::unique_ptr<common::abstract_target> &&at);

  [[nodiscard]] common::abstract_target const *
  try_to_determine_target(std::string_view const dep_raw_name,
                          std::string_view const relative_to_project,
                          std::string_view const relative_to_file) const;
  [[nodiscard]] common::abstract_target const *
  find_target_by_resolved_name(std::string_view const tgt_resolved_name) const;

  struct categorized_targets {
    // not owning any pointer(s):
    std::unordered_set<common::abstract_target const *> blocked_targets;
    std::unordered_set<common::abstract_target const *> buildable_targets;
  };

  [[nodiscard]] categorized_targets
  get_all_dependencies_of(std::vector<common::abstract_target const *> &&tgts);

  [[nodiscard]] build_request
  make_build_request(common::abstract_target const *const tgt);

  void process_target_build(common::abstract_target const *const tgt);

  void process_target_builds(
      std::unordered_set<common::abstract_target const *> &tgts);

  void scheduler_commit_build_requests();

  [[nodiscard]] bool any_pending_results() const;

  [[nodiscard]] common::abstract_target const *get_built_target();

  // approximately 7 methods above (and few members below) are used only in the
  // following method; TODO refactor it (e.g. separate class, etc.)
  void build_targets_impl(std::vector<common::abstract_target const *> &&tgts);

  // this is for unit-test specific situations -> TODO consider removing it
  // not owning any pointer(s):
  std::unordered_set<common::abstract_target const *> built_targets;

  struct resolved_deps {
    bool resolved{false};
    long long already_built{0};
    // what "this" needs; not owning any pointer(s):
    std::vector<common::abstract_target const *> deps;
    // what needs "this"; not owning any pointer(s):
    std::unordered_set<common::abstract_target const *> dep_of;
  };

  [[nodiscard]] bool
  resolve_deps_for_impl(common::abstract_target const *const at,
                        resolved_deps &res_deps);

  // not owning any pointer(s):
  std::unordered_map<common::abstract_target const *, resolved_deps>
      target_resolved_deps;

  long long unresolved{0};

  std::vector<build_request> pending_build_requests;
  std::vector<build_result> up_to_date_targets;
  scheduler &sched;

private:
  processed_targets(processed_targets const &) = delete;
  processed_targets &operator=(processed_targets const &) = delete;
  processed_targets(processed_targets &&) = delete;
  processed_targets &operator=(processed_targets &&) = delete;
};

} // namespace build_cxx::driver
