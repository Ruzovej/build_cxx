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

#include "build_cxx/driver/scheduler.hxx"

#include <iostream>
#include <stdexcept>

namespace build_cxx::driver {

scheduler::scheduler(
    common::fs_proxy *const fs,
    build_request_comparators_chain::comparators_chain &&aComps,
    int const n_workers, bool const aVerbose) noexcept
    : verbose{aVerbose}, comps{std::move(aComps)},
      todo{build_request_comparators_chain{fs, comps}} {
  workers.reserve(std::max(n_workers, 1));

  for (int idx{0}; idx < workers.capacity(); ++idx) {
    workers.emplace_back([this]() {
      while (true) {
        build_result res;

        try {
          build_request task;

          {
            std::unique_lock lck{mtx_todo};
            cv_todo.wait(lck, [&]() {
              // force 2 lines
              return !should_run || !todo.empty();
            });

            if (!should_run) {
              break;
            }

            task = todo.top();
            todo.pop();
          }

          res.tgt = task.tgt;
          res.newest_dep_status = task.newest_dep_status;

          task.tgt->run_recipe(*task.deps);

          res.success = true;
        } catch (std::exception const &e) {
          if (verbose) {
            if (res.tgt) {
              std::cerr << "Error in worker thread when processing '"
                        << res.tgt->name << "': " << e.what() << '\n';
            } else {
              std::cerr << "Error in worker thread: " << e.what() << '\n';
            }
          }
        } catch (...) {
          if (verbose) {
            if (res.tgt) {
              std::cerr << "Unknown error in worker thread when processing '"
                        << res.tgt->name << "'\n";
            } else {
              std::cerr << "Unknown error in worker thread\n";
            }
          }
        }

        {
          std::lock_guard lck{mtx_done};
          done.push(res);
        }

        cv_done.notify_one();
      }
    });
  }
}

scheduler::~scheduler() noexcept {
  {
    std::lock_guard lck{mtx_todo};
    should_run = false;
  }

  cv_todo.notify_all();

  for (auto &worker : workers) {
    worker.join();
  }
}

void scheduler::schedule_builds(std::vector<build_request> const &tgts) {
  if (tgts.empty()) {
    return;
  }

  n_handled_targets += tgts.size();

  {
    std::lock_guard lck{mtx_todo};
    for (auto const &rq : tgts) {
      todo.push(rq);
    }
  }

  if (workers.size() <= tgts.size()) {
    // more jobs than workers
    cv_todo.notify_all();
  } else if (tgts.size() == 1) {
    // special (and probably frequent) case
    cv_todo.notify_one();
  } else {
    // or is `cv_todo.notify_all();` "cheaper"?!
    for (auto const &_ : tgts) {
      cv_todo.notify_one();
    }
  }
}

build_result scheduler::get_build_result() {
  if (n_handled_targets == 0) {
    throw std::runtime_error{
        "Workers are idle, without any job to complete nor to hand over"};
  }

  build_result res;

  {
    std::unique_lock lck{mtx_done};

    cv_done.wait(lck, [this]() {
      // force 2 lines
      return !done.empty();
    });

    res = done.front();
    done.pop();
  }

  --n_handled_targets;

  if (res.tgt == nullptr) {
    throw std::runtime_error{
        "Serious error - worker failed to provide (finished) target"};
  } else if (!res.success) {
    throw std::runtime_error{"Failed to build target '" +
                             res.tgt->resolved_name + '\''};
  }

  return res;
}

void scheduler::discard_all_running_tasks() {
  while (n_handled_targets > 0) {
    try {
      // discard it:
      static_cast<void>(get_build_result());
    } catch (std::exception const &e) {
      if (verbose) {
        std::cerr << e.what() << '\n';
      }
    } catch (...) {
      if (verbose) {
        std::cerr << "Unknown error when discarding running tasks\n";
      }
    }
  }
}

} // namespace build_cxx::driver
