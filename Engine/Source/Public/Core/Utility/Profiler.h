// Copyright deRenevo. All rights reserved.

#pragma once

#if defined(TRACY_ENABLE)
#include "tracy/Tracy.hpp"

#define RG_PROFILER_FRAME() FrameMark
#define RG_PROFILER_ZONE() ZoneScoped
#define RG_PROFILER_ZONE_NAMED(name) ZoneScopedN(name)
#define RG_PROFILER_PLOT(name, value) TracyPlot(name, value)
#else
#define RG_PROFILER_FRAME() ((void)0)
#define RG_PROFILER_ZONE() ((void)0)
#define RG_PROFILER_ZONE_NAMED(name) ((void)0)
#define RG_PROFILER_PLOT(name, value) ((void)0)
#endif
