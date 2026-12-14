// SPDX-FileCopyrightText: 2026 dd99
// SPDX-License-Identifier: Apache-2.0

// Every header of this component declares its names in the component's version namespace (dd99xx_scope_v1):
// one name per header is named through it, so a header that misses the namespace does not compile.
// When adding a header, add its first public name here.
#include <dd99xx/scope/scope_exit.hpp>

namespace versioning_check
{
    using dd99xx_scope_extensions_namespace::dd99xx_scope_v1::scope_exit; // dd99xx/scope/scope_exit.hpp
}

int main() { return 0; }
