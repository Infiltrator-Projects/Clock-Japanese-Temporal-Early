# Reading the Early Edo Japanese Temporal Clock

Dawn is 36 ordinary minutes before computed sunrise and dusk 36 minutes after computed sunset. Day periods are U (6 bells), Tatsu (5), Mi (4), Uma (9), Hitsuji (8), Saru (7). Night periods are Tori (6), Inu (5), I (4), Ne (9), Ushi (8), Tora (7).

If the model's sunrise and sunset are 06:00 and 18:00 apparent solar time, dawn and dusk are 05:24 and 18:36. Each daylight toki is 132 minutes, so the transition from U to Tatsu is 07:36. Each night toki is 108 minutes.

## Calculation

Use solar declination and a 0.833-degree horizon correction to compute sunrise/sunset in apparent solar coordinates. Extend the day by 2160 seconds on each side, reject boundaries at or beyond midnight, then divide each day/night span into six. Render the localised branch and bell count and schedule the next visible boundary.

## Limits

No seconds subdivisions are offered. Requires valid latitude and longitude. Impossible crossings or invalid extended day boundaries produce N/A. The calculations are a modern reconstruction and not observations of an individual historical instrument. The solar model assumes an idealised sea-level horizon and standard depression. Local terrain and weather are not modelled.

## Background

The early Edo profile represents the pre-Kansei Japanese dawn/dusk convention. It differs from the later model based on a specified solar depression angle, even though both use the same branch/bell sequence.

The model is implemented in [clock.hpp](../src/clock.hpp) and checked separately in [reference.hpp](../tests/reference.hpp).
