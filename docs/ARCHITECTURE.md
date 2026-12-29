# How the clock works

The [entry points](../src/provider.cpp) expose immutable metadata and two callbacks. The provider validates input before calculating a reading. The [formatter](../src/format.hpp) measures the UTF-8 bytes before committing any output. A buffer needs the entire label plus its final zero byte. Failed calls preserve the previous buffer and length.

[Clock rules](../src/clock.hpp) select the next visible transition from the supplied instant. Timers are positive integral milliseconds. All evaluation state is private to the call. There is no heap, file access, global locale or background polling thread.

Use solar declination and a 0.833-degree horizon correction to compute sunrise/sunset in apparent solar coordinates. Extend the day by 2160 seconds on each side, reject boundaries at or beyond midnight, then divide each day/night span into six. Render the localised branch and bell count and schedule the next visible boundary.

[The ABI check](../tools/check-elf.sh) fails the build on unexpected exports, imports, shared libraries or startup hooks. The final Debian payload is extracted and tested again.
