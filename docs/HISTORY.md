# Early Edo Japanese Temporal Clock — history and practice

[Reference manual](GUIDE.pdf) · [Calculation model](MODEL.md) · [Validation](VALIDATION.md)

- [Six at dawn, six at dusk](#article-52)
- [The bowl and the gong](#article-37)
- [A hundred marks on water](#article-49)
- [The double hour at midnight](#article-50)
- [Twilight measured from Kyoto](#article-53)

<a id="article-52"></a>

## Six at dawn, six at dusk

> Someone who heard six strokes in an Edo town might be starting work or bringing it to an end. Both dawn and dusk were six. A listener could supply the missing half of the message simply by looking at the light.

| Date or term | Context |
|---|---|
| Before Edo | The Nihon Shoki records an early water clock. Fixed divisions had a place in court life during the Nara and Heian periods. Unequal seasonal hours were used in medieval Japan. Both approaches appear in the Edo period. |
| 1551 | A mechanical clock figured among gifts from Francis Xavier to Ouchi Yoshitaka in Suo, in present-day Yamaguchi Prefecture. The account documents an encounter with a European instrument. Making one follow Japanese seasonal hours posed a separate challenge. |
| Mid-seventeenth century | Hour bells connected by warning strokes spread across communities. Castle signals ordered official business. A temple might use an incense clock to organise services. An audible signal let people share a time without owning a clock. |
| Late seventeenth century | A double foliot allowed separate oscillating bars to govern day and night. A mechanism could switch between them at the boundaries. The keeper moved small weights as the seasons changed. |

### A clock made for the room

A lantern clock could stand prominently indoors. A slim pillar clock used the vertical travel of a weight. A small watch could take the form of a pillbox. The range of surviving wadokei reflects different spaces and owners as well as different solutions to seasonal motion.

### The order a listener heard

| Date or term | Context |
|---|---|
| Daylight | Six at dawn, then five and four. Nine marks noon, followed by eight and seven. Each interval lasts one sixth of the period between the morning and evening boundaries. |
| Darkness | Six at dusk begins the same numerical sequence. Nine now belongs to midnight. The Rat names the midnight division and the Horse the midday one. |
| The two sixes | Ake-mutsu means the morning six and kure-mutsu the evening six. The two phrases identify the turning points that a single number leaves ambiguous. |

### How light became a number

One account describes the threshold of useful light by the visibility of lines on a hand. A numerical convention extended the working day by one fortieth of a full day at either end. That is thirty-six minutes, or two and a half units on a scholar’s hundred-part scale. Koku can signify one of those small units or an ordinary seasonal division. The context determines the length.

### What the earlier model represents

Local castle towns used their own solar references. The historical literature also describes boundaries at sunrise and sunset themselves. The project’s early setting selects the fixed extension. It cannot establish the rule used in every town or decade.

With sunrise at 05:00 and sunset at 19:00, the model gives 04:24 and 19:36. Each daytime interval lasts 152 minutes and each night interval 88. The program requires real model crossings and a night of positive length. If the extension consumes the whole night, neither sequence can be assigned reliably.

<a id="article-37"></a>

## The bowl and the gong

Related system · [Clock-Indian-Ghati](https://github.com/Infiltrator-Projects/Clock-Indian-Ghati/blob/main/docs/GUIDE.pdf)

> A copper bowl from Sri Lanka has a tiny opening lined with gold. Place it on water and it slowly fills. After about twenty-four minutes it sinks. In South Asian timekeeping that deceptively simple action could give a monastery, court or town a public unit of time.

| Date or term | Context |
|---|---|
| Early Indian texts | Vedic literature names broad parts of daylight from dawn to evening. By the period of the Brahmanas, a scheme of thirty muhurtas divided the full day. One such division corresponds to forty-eight minutes, twice the later ghati. |
| From the fifth century CE | Evidence for organised timekeeping includes Buddhist monasteries, royal establishments and town squares. Drums and gongs turned an event seen by one attendant into information shared by a community. |
| 1526–30 | Babur recorded the Indian ghari and the pahr, or watch. He compared the watch with the Persian pas he knew from Central Asia. In his account a gong announced successive fillings. He ordered changes to the signal so listeners could identify the watch as well. |
| Nineteenth century | A Malayalam grammar published in 1841 recorded the nazhika and its subdivisions. In 1871 a collector reported Indian water clocks to the Bavarian Academy. Dictionaries and surviving metal bowls preserve different kinds of evidence for the same measure. |

### What the vessel measures

An outflow clock loses water through a small opening. An inflow clock collects it. The sinking bowl combines filling and flotation. Its loss of buoyancy signals that an interval has ended. A keeper must lift, empty and refloat the bowl, then keep count. One surviving bowl alone cannot tell us the local announcement rule.

### Names and scales across South Asia

| Date or term | Context |
|---|---|
| Sanskrit texts | Ghati and ghatika occur alongside names such as nadi and nadika. In the convention surveyed by Fleet, sixty of these units make a mean day between successive mean sunrises. |
| Mughal India | The ghari measured a short interval. The pahr placed it in a longer sequence of four daytime and four night watches. The ghariyal was the suspended instrument that carried the announcement. |
| Kerala | A nazhika contains sixty vinazhika. Each lasts twenty-four seconds, the same length as the pala used here. Two nazhika make a muhurtham. |
| Sri Lanka | The Clockmakers’ Museum records a comparable sinking period for its copper bowl. Its maker and date are unknown. The object does not establish which local terminology its keeper used. |

### A reading after sunrise

Let the computed sunrise be 06:12. At 08:24 exactly 132 minutes have elapsed. Five ghati account for 120 minutes. The remaining twelve minutes give thirty pala. Six hours after sunrise the reading is fifteen ghati. Civil noon would yield that number only if sunrise happened to be at 06:00.

### Why sixty can appear

A nominal day contains sixty ghati, but actual sunrises can be more than twenty-four hours apart. The program waits for the next computed rising and can therefore show sixty. It searches a bounded window for an earlier usable sunrise. A missing event leaves the reading unavailable. Mountains, weather and the delay between emptying and replacing a real bowl lie outside this model.

<a id="article-49"></a>

## A hundred marks on water

Related system · [Clock-Chinese-Ke](https://github.com/Infiltrator-Projects/Clock-Chinese-Ke/blob/main/docs/GUIDE.pdf)

> One hundred marks make a neat day until a timekeeper tries to fit them to twelve named periods. A surviving way of reconciling the scales gives each half-period four large marks and one much smaller one. The small marks together supply the missing four.

| Date or term | Context |
|---|---|
| Western Han | Evidence for the hundred-part division includes early water clocks. A study comparing five instruments draws on excavated bronze vessels and earlier descriptions. It examines how an indicator descended as water escaped and how closely its scale could measure time. |
| Around the Han transition | The Henan Museum places the development of a multi-stage inflow design around the transition from Western to Eastern Han. Upper vessels supplied water to those below. A steadier supply improved the relation between the level and the time. |
| Yuan administration | The Bureau of Astronomy continued to depend on water clocks and shadow measurements even when elaborate mechanical devices existed. A Guangzhou instrument dated 1316 has four vessels arranged vertically. |
| 1645 | The Qing calendar reform established a day of ninety-six ke. Johann Adam Schall von Bell devoted one of six questions in his explanation of the new calendar to the change from one hundred. |
| 1833 | A Qing edition of that explanation survives in the Library of Congress. It preserves the argument for a unit of fifteen minutes that fits the named hours exactly. |

### A seasonal scale

A fixed duration can coexist with a changing sunrise. Different rods could indicate where dawn and evening fell on the scale at different seasons. Descriptions of replacement schedules concern the relation between the instrument and the calendar. They do not imply that every individual ke expanded in summer.

### A calculation with the old marks

| Date or term | Context |
|---|---|
| Whole day | Divide 86,400 seconds by 100. The result is 864 seconds, or 14 minutes 24 seconds. The hundredth interval begins at 23:45:36. |
| Small mark | One sixth of 864 seconds is 144 seconds. Four full marks and one small mark give 3,600 seconds, exactly one modern hour. |
| Double hour | Two of those groups give eight full marks and a third. Three double hours contain twenty-five marks. The lengths agree over six hours even though individual boundaries differ. |
| Reformed measure | With ninety-six marks each lasts fifteen minutes. A double hour contains eight. At midday forty-eight marks have elapsed on this scale and fifty on the older one. |

### Reading the same inscription twice

Consider a duration of three ke. On a hundred-mark reckoning it lasts 43 minutes 12 seconds. Under the Qing reform it lasts 45 minutes. The difference of 108 seconds is large enough to affect comparisons between closely spaced observations. Translating every occurrence as a quarter of an hour silently chooses the second scale.

### What the display selects

The clock counts completed marks from supplied local civil midnight. It shows 00 until 00:14:24, then 01. At 06:00 it gives 25 and at 18:00 it gives 75. The final interval bears 99 because it is still in progress. Its model takes no water temperature, vessel shape or astronomical position. This makes a reproducible comparison with a modern clock. Recovering an observation from a historical station would additionally require its time reference, instrument and date.

<a id="article-50"></a>

## The double hour at midnight

Related system · [Clock-Chinese-Time](https://github.com/Infiltrator-Projects/Clock-Chinese-Time/blob/main/docs/GUIDE.pdf)

> Two births on different civil dates can belong to the same Chinese double hour. Zi begins at eleven in the evening, reaches its centre at midnight and ends at one in the morning. Date, hour name and position within the hour answer separate questions.

| Date or term | Context |
|---|---|
| A cycle of names | The twelve Earthly Branches carry associations with animals, directions and periods of time. Their use to name a part of the day belongs to a wider vocabulary also used for months and years. An animal alone cannot identify the unit intended. |
| 1272 | Beijing traces the paired bell and drum timekeeping centre to the Yuan capital. It served successive Yuan, Ming and Qing administrations. The signal could carry beyond the building where an official took a reading. |
| Fourteenth century | A water clock in Guangzhou dated 1316 illustrates one way to display double hours. A rising level moved an indicator against a scale. The official responsible for reporting time relied on a physical measurement as well as a sequence of names. |
| Ming and Qing Beijing | The surviving Drum Tower dates to the Ming. The Bell Tower was rebuilt under the Qing and houses a bell cast in the Ming Yongle era. The date of the monument, bell and institution need not coincide. |
| 1645 and after | The change to ninety-six marks per day simplified the subdivision of each double hour. The twelve branch names could remain while the duration of a smaller unit changed. |

### A city after dark

A text can also describe the night by watches, or geng. A watch belongs to a division of darkness. A shichen belongs to a cycle through the full day. Identifying the noun is as important as recognising the numeral.

### The complete sequence

The conventional equivalents below include the starting boundary and exclude the end. Each group covers six civil hours. Zi begins on the evening side of midnight.

| Date or term | Context |
|---|---|
| Night | Zi 23:00–01:00, Chou 01:00–03:00, Yin 03:00–05:00. |
| Morning | Mao 05:00–07:00, Chen 07:00–09:00, Si 09:00–11:00. |
| Midday and afternoon | Wu 11:00–13:00, Wei 13:00–15:00, Shen 15:00–17:00. |
| Evening | You 17:00–19:00, Xu 19:00–21:00, Hai 21:00–23:00. |

### The initial and central halves

Chu identifies the beginning and zheng the centre. In the finer display, 23:40 is in the first half of Zi and 00:20 is in its second. The two halves are each sixty ordinary minutes. Traditional associations such as Mao with sunrise and Chen with the morning meal convey the rhythm of a day. Actual sunrise varies with place and season.

### When twelve becomes sixty

Pairing successive branches with ten Heavenly Stems produces sixty combinations. Across a continuous sequence of double hours the pairs repeat after five days. The hour stem depends on the day stem. A combined record of year, month, day and hour supplies the Eight Characters used in traditional natal interpretation. The standalone branch display cannot recover this larger record.

### A regional comparison

Japanese seasonal clocks used related animal names while varying the lengths of their intervals. Here the supplied civil offset controls every boundary. A repeated civil hour during a local clock change can repeat a half-period. The software has no rule for deciding which almanac date an author attached to late Zi.

<a id="article-53"></a>

## Twilight measured from Kyoto

Related system · [Clock-Japanese-Temporal](https://github.com/Infiltrator-Projects/Clock-Japanese-Temporal/blob/main/docs/GUIDE.pdf)

> Thirty-six minutes after sunset, the Sun can be deeper below the horizon in one town than in another. In 1797 Takahashi Yoshitoki used the geometry of the Sun’s path at Kyoto to define twilight by a depth below the horizon. That decision changed the length of the hour.

| Date or term | Context |
|---|---|
| Eighteenth century | The Seiko Museum describes a Wakayama farmer’s diary recording coordinated irrigation. Neighbouring villages depended on knowing when water should pass from one group to the next. In Edo, temple gates could follow a distant town bell. |
| 1797 | Takahashi calculated the position of the Sun at the equinoxes for Kyoto. He obtained a depression of 7°21′40″ for its centre. His work drew on Western astronomy transmitted through books produced by missionaries in China. |
| 1851 | Tanaka Hisashige completed the Man-nen Dokei, or Myriad Year Clock. A spring-driven mechanism automatically adjusted the positions of the seasonal hour markers. One instrument brought together different displays and ways of measuring time. |
| 1872–73 | The Meiji calendar reform ended the official use of seasonal hours. The old date that would have been the third day of the twelfth month became 1 January 1873. The change involved both the date and the division of the day. |
| 1886–88 | Imperial Ordinance 51 established the meridian of 135° east. National standard time took effect on 1 January 1888. Equal hours and a single national reference arrived in separate steps. |

### A surviving witness

Japan’s cultural heritage register records Tanaka’s clock as an Important Cultural Property designated in 2006. Its machinery preserves a solution to keeping seasonal time even after the public requirement for that solution disappeared.

### One angle across many towns

| Date or term | Context |
|---|---|
| Kyoto | The calibration used an equinoctial Sun and a particular latitude. The calculated depth provides a rule that can be taken to another place or season. The time between sunset and the crossing then varies. |
| East and west | Places separated by one degree of longitude differ by about four minutes in local mean solar time. A castle town farther east reaches its local noon earlier in universal time. |
| North and south | At different latitudes the Sun meets the horizon at different angles. A shallow path takes longer to reach the same depression. The morning and evening boundaries move, changing the length of all six intervening divisions. |

### Reconstructing an entry in a diary

Suppose the calculated morning and evening sixes for one date are 04:18 and 19:42. The daylight span is 924 minutes, so each daytime interval lasts 154 minutes. Five begins at 06:52, four at 09:26 and nine at noon. Eight begins at 14:34 and seven at 17:08. The night intervals last 86 minutes each. These illustrative times show why translating every toki as two hours loses information.

### The precision of a bell

The software uses the depression of the solar centre directly. Applying another correction for the upper edge of the Sun would move the boundary twice. At high latitudes twilight may never reach the required depth. The display then reports N/A. A calculated instant cannot tell us when an individual keeper struck a bell, how long the sound took to travel or whether a writer rounded the time.
