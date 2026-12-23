#pragma once

//! The plugin version (its git tag at configure time; git describe suffix for
//! dev builds, "unknown" outside a git checkout).
#ifndef LLAMA_VERSION_STRING
#  define LLAMA_VERSION_STRING "unknown"
#endif

namespace LlamaCpp {

//! The plugin version as a C string (see LLAMA_VERSION_STRING).
inline constexpr char pluginVersion[] = LLAMA_VERSION_STRING;

} // namespace LlamaCpp