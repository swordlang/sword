#pragma once

#include "ir.h"

#include <string>
#include <vector>

// A split build: every package becomes an object of its own, kept in the cache
// under the hash of its LLVM IR and of how it was compiled, so a package that
// did not change is not handed to LLVM again. The objects come back in `objects`
// for the link.
bool compile_split(const IrModule &mod, const std::string &opt_level,
                   const std::string &target, const std::string &cpu,
                   const std::string &scratch,
                   std::vector<std::string> &objects);

// What the linker needs told to drop the functions nothing calls: the runtime's,
// which LLVM never sees, and in a split build the program's own too.
std::vector<std::string> dead_strip_link_flags(const std::string &target);

// What clang is told when it compiles the program's IR: a section per
// function for that linker, the instruction set `--cpu` names, and never to
// fuse a multiply with an add.
std::vector<std::string> compile_flags(const std::string &target,
                                       const std::string &cpu);

// Whether `--cpu` names a level shield builds for, on the machine `target`
// names (this one when empty); says why when it does not.
bool cpu_level_ok(const std::string &target, const std::string &cpu);

// `shield clean`: everything --split kept. Objects nothing has used for thirty
// days go by themselves.
int clean_command(const std::vector<std::string> &args);
