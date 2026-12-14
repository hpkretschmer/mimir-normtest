#include <mim/plugin.h>

#include "mim/plug/normtest/autogen.h"

using namespace mim;

/// Registers the normalizers for the Axm%s of this Plugin.
MIM_PLUGIN_ENTRY(normtest) { plugin.register_normalizers = plug::normtest::register_normalizers; }
