# Exhausts

In a real car the engine makes the pulses, and the exhaust decides a large part of what you hear: the pipes, the catalytic
converter, the resonator, the muffler and the tips. RenewedEngine simulates that line, so **changing the exhaust changes the
sound**.

Each car has a **stock line**. Each exhaust part from the garages selects a **tuning line**. The game tells which part is
fitted (`CVehicle::GetReplacementUpgrade`, slot 19), and the sound changes within half a second.

The lines are in each pack's `exhausts.json`. The tuning lines are the same in both packs, the stock lines are not. The tables of
stock lines are written from these files by `tools/doc_tables.py`.

## Tuning lines

**Every tuning line drops the catalytic converter and the resonators, and keeps only the final muffler.** The car is louder, and
the unburnt fuel no longer burns in the cat: the pops, bangs and flames come through. A cone filter comes with it, so the intake
and the turbo are heard more.

Most tuning lines **change the car's stock line** (`"base": "stock"`) instead of replacing it: a large exhaust on a small four is
still a small four.

| Shop | Part | Line | What it is |
|---|---|---|---|
| Transfender | `exh_b_s` (1022) | `tf-small` | the stock final muffler, a slightly bigger tip |
| | `exh_b_m` (1021) | `tf-medium` | a bigger tip |
| | `exh_b_l` (1020) | `tf-large` | a wider pipe, a straight-through muffler, a large tip |
| | `exh_b_t` (1019) | `tf-twin` | a sport muffler, twin tips |
| | `exh_b_ts` (1018) | `tf-upswept` | a short straight-through muffler, twin upswept tips |
| Wheel Arch Angels | Alien | `waa-alien` | a wide pipe, a short muffler, one huge tip: deep, with pops |
| | X-Flow | `waa-xflow` | a short sport muffler, twin tips: raspy, higher |
| | Alien, Sultan | `sultan-alien` | the same idea, a complete line of its own |
| | X-Flow, Sultan | `sultan-xflow` | the same idea, a complete line of its own |
| Loco Low Co. | `exh_lr_*1` | `loco-low-1` | a glasspack instead of the muffler, chrome twin pipes: a long hollow burble |
| | `exh_lr_*2` | `loco-low-2` | a wider pipe, a short straight-through muffler, one big tip: deep, with pops |

Which car can take which part is in the game's `data/carmods.dat`, and in the last column of [VEHICLES.md](VEHICLES.md):

- **Transfender**: about 35 cars.
- **Wheel Arch Angels** (Alien / X-Flow): sultan `exh_a_s` / `exh_c_s` (1028 / 1029), elegy `exh_a_l` / `exh_c_l` (1034 / 1037), flash
  `exh_a_f` / `exh_c_f` (1046 / 1045), stratum `exh_a_st` / `exh_c_st` (1064 / 1059), jester `exh_a_j` / `exh_c_j` (1065 / 1066),
  uranus `exh_a_u` / `exh_c_u` (1092 / 1089).
- **Loco Low Co.** (1 / 2): broadway `exh_lr_br` (1044 / 1043), blade `exh_lr_bl` (1104 / 1105), slamvan `exh_lr_slv`
  (1113 / 1114), remingtn `exh_lr_rem` (1126 / 1127), savanna `exh_lr_sv` (1129 / 1132), tornado `exh_lr_t` (1136 / 1135).

## How loud a tuning line is

A freer line comes out louder by itself, up to what the output can hold: only the short cracks of its waves may reach the limit, or
the body of the sound would turn into a buzz. No line needs a volume of its own.

Measured offline at full throttle, from the chase camera, A-weighted, against the same car's stock line:

| Car and line | Realistic | Vanilla |
|---|---|---|
| Sentinel, Transfender `tf-large` | +5.3 dB | +3.1 dB |
| Elegy Alien | +4.3 dB | +5.9 dB |
| Elegy X-Flow | +3.6 dB | +5.5 dB |
| Sultan Alien | +3.4 dB | +2.8 dB |
| Sultan X-Flow | +3.6 dB | +2.6 dB |
| Tornado Loco Low 1 | +4.1 dB | +3.0 dB |
| Tornado Loco Low 2 | +3.8 dB | +3.2 dB |
| Blade Loco Low 1 | +4.1 dB | +4.5 dB |
| Blade Loco Low 2 | +3.8 dB | +4.4 dB |

## Stock lines: Realistic

The exhaust of each car's real-life equivalent.

<!-- table: Realistic -->

| Line | What it is | Cars |
|---|---|---|
| `sultan-stock` | Cat, resonator, muffler, single tip | sultan |
| `v8-classic-single` | Single pipe, big round muffler, long tailpipe | glendale, glenshit, oceanic, tornado, hermes, remingtn, broadway, esperant, greenwoo, regina, romero, virgo, blade, hustler, burrito |
| `v8-muscle-dual` | Wide pipe, small turbo-style mufflers, twin tips | voodoo, stallion, sabre, clover, savanna, tampa, bloodra, phoenix |
| `v8-sedan-dual` | Catalytic converter, resonator, muffler, twin tips | emperor, copcarla, copcarsf, copcarvg, premier, taxi, tahoma, washing, elegant, stretch, buccanee, feltzer, stafford |
| `supercar-twin-turbo` | Two turbos, cat, short muffler across the back, twin tips | turismo, supergt |
| `gt-quad` | Short sports muffler, four centre tips | sandking, infernus |
| `v10-side` | Short side pipes under the doors | banshee |
| `v12-supercar-stock` | Cat, long pipe, big transverse muffler, twin tips | cheetah |
| `flat6-rear` | Cat and a big box muffler right behind the engine, twin tips | comet |
| `compact-single` | Cat, small resonator, small muffler, one thin tip | bravura, previon, primo, manana |
| `v6-single` | Y-pipe, cat, resonator, long muffler, one tip | cadrona, rumpo, fortune, intruder, sunrise, willard, merit, nebula, solair, majestic |
| `i6-classic-single` | Single pipe, round muffler, tailpipe | cabbie, peren |
| `i6-sedan-twin` | Cat, centre resonator, rear muffler, twin tips | sentinel, admiral, vincent, windsor |
| `pickup-side` | Cat, long pipe, muffler, side exit before the rear wheel | mesa, bobcat, sadler, sadlshit, walton, landstal, mule, mrwhoop |
| `truck-stack` | Big muffler behind the cab, vertical chrome stack | linerun, rdtrain, petro, packer, flatbed, barracks, dozer, combine |
| `bus-under` | Long underfloor pipe, big box muffler, short tailpipe | cement, trash, dft30, firetruk, firela, enforcer, securica, swatvan, fbitruck, benson, yankee, bus, coach |
| `sport-compact-stock` | 4-2-1 headers, cat, resonator, muffler, one oval tip | blistac, club, stratum |
| `tuner-turbo-stock` | Downpipe, cat, resonator, muffler, one round tip | flash, uranus |
| `rotary-stock` | Cat, a long centre pipe, a resonator, one muffler, twin tips | zr350 |
| `i6-turbo-stock` | Twin downpipes into one, cat, resonator, muffler, twin tips | elegy, jester |
| `v6-turbo-stock` | Cat, resonator, transverse muffler, twin tips | euros, alpha |
| `v8-sport-dual` | Cats, an X-pipe, two sports mufflers, twin tips | slamvan, buffalo, bullet |
| `v8-truck-single` | Y-pipe, cat, long pipe, big muffler, one tip under the bumper | fbiranch, huntley, patriot, rancher, rnchlure, yosemite, duneride |
| `race-side` | Oval racer: collectors into side pipes, no muffler | hotring, hotrina, hotrinb |
| `flat4-rear` | Heater boxes, one muffler across the back, two pea-shooter tips | camper |
| `buggy-open` | Dune buggy: a merge collector and one short stinger, no muffler | bfinject, bandito |
| `diesel-v8-under` | Down pipe, long pipe, big muffler, side exit | picador, copcarru, ambulan, pony, boxville, boxburg, journey, newsvan, topfun, towtruck, utility, moonbeam, hotdog |
| `farm-stack` | Farm stack: a short muffler and a vertical pipe with a rain cap | tractor |
| `tank-grille` | Tank: two big mufflers and short pipes into an armoured grille | dumper, rhino |
| `small-single` | Small engine: a can muffler and a short stub | mower, sweeper, tug |
| `bike-i4-can` | Sport bike: 4-2-1 header, a box under the belly, one can at the side | pcj600, fcr900, bf400, copbike |
| `gp-chambers` | Grand Prix two-stroke: four expansion chambers, small carbon silencers | kart, nrg500, sanchez |
| `scooter-can` | Scooter: a small chamber under the engine and a can by the back wheel | faggio, pizzaboy |
| `shotgun-duals` | Cruiser: two staggered shotgun pipes with slim baffles | freeway, wayfarer |
| `dirt-single` | Dirt bike: a long header and a short muffler with a spark arrestor | quad |
| `monster-zoomies` | Monster truck zoomies: one open pipe per cylinder, four a side, pointing up out of the body | monster, monstera, monsterb |
| `hotrod-zoomies` | Zoomies: one short open pipe per cylinder, four a side, no collector, no muffler | hotknife |

<!-- end -->

## Stock lines: Vanilla

Named `layout-kind-outlets` after the pack's own engines: a V10 needs a `v10-` line. The pipes are sized by the engine's
capacity. One or two outlets, or a stack, as in the game's files (`handling.cfg` and the model's exhaust frame).

<!-- table: Vanilla -->

| Line | What it is | Cars |
|---|---|---|
| `f4-open-single` | Flat-four buggy: collector and a short open pipe, no muffler, one outlet | bfinject |
| `f4-rear-single` | Flat-four rear engine: one muffler across the back, one outlet | camper |
| `i3-bike-dual` | Inline-three motorbike: box under the engine, one can a side, two outlets | pcj600 |
| `i4-bike-dual` | Inline-four motorbike: box under the engine, one can a side, two outlets | copbike, wayfarer |
| `i4-bike-single` | Inline-four motorbike: box under the engine, one can a side, one outlet | bf400 |
| `i4-classic-single` | Inline-four 70s car: resonator, big round muffler, long tailpipe, one outlet | peren |
| `i4-compact-single` | Inline-four small car: catalytic converter, small resonator, two mufflers, a thin tip, one outlet | bravura, previon, manana |
| `i4-midsize-single` | Inline-four family car: catalytic converter, resonator, one long muffler, one outlet | intruder, sunrise |
| `i4-offroad-single` | Inline-four off-roader: catalytic converter, long pipe, big muffler high under the body, one outlet | fbiranch, rancher, rnchlure |
| `i4-sedan-single` | Inline-four sedan: catalytic converter, centre resonator, big rear muffler, one outlet | vincent, stafford |
| `i4-sport-dual` | Inline-four sports car: catalytic converter, resonator, sports muffler, two outlets | sultan, flash, stratum, uranus, elegy, jester, phoenix |
| `i4-sport-single` | Inline-four sports car: catalytic converter, resonator, sports muffler, one outlet | blistac |
| `i4-super-dual` | Inline-four supercar: catalytic converter, short pipe, wide muffler across the back, two outlets | supergt |
| `scooter-can` | Scooter: a small chamber under the engine and a can by the back wheel | faggio, pizzaboy |
| `single-dirt-single` | Single dirt bike: long header, short muffler with a spark arrestor, one outlet | sanchez, quad |
| `small-can` | Small engine: a can muffler and a short stub | kart, mower |
| `v10-super-dual` | V10 supercar: catalytic converter, short pipe, wide muffler across the back, two outlets | cheetah |
| `v2-chopper-dual` | V-twin chopper: two slim pipes with baffles, two outlets | freeway |
| `v4-bike-dual` | V4 motorbike: box under the engine, one can a side, two outlets | nrg500 |
| `v4-bike-single` | V4 motorbike: box under the engine, one can a side, one outlet | fcr900 |
| `v6-sport-dual` | V6 sports car: catalytic converter, resonator, sports muffler, two outlets | bullet |
| `v6-super-quad` | V6 supercar: catalytic converter, short pipe, wide muffler across the back, four outlets | turismo |
| `v8-classic-single` | V8 70s car: resonator, big round muffler, long tailpipe, one outlet | cabbie, glendale, glenshit, oceanic, tornado, esperant, greenwoo, regina, romero, virgo |
| `v8-cruiser-dual` | V8 50s cruiser: hollow steel mufflers, long tailpipes, two outlets | hermes, remingtn |
| `v8-cruiser-single` | V8 50s cruiser: hollow steel mufflers, long tailpipes, one outlet | broadway |
| `v8-luxury-dual` | V8 luxury car: catalytic converters, resonators, two mufflers a side, two outlets | euros, stretch, feltzer, windsor |
| `v8-midsize-single` | V8 family car: catalytic converter, resonator, one long muffler, one outlet | cadrona, primo, fortune, willard, merit, nebula, solair, majestic |
| `v8-muscle-dual` | V8 muscle car: wide pipe, muffler, resonator in the tailpipe, two outlets | stallion, blade, slamvan |
| `v8-muscle-single` | V8 muscle car: wide pipe, muffler, resonator in the tailpipe, one outlet | voodoo, sabre, buccanee, clover, savanna, hustler, bloodra, monster, monstera, monsterb |
| `v8-offroad-single` | V8 off-roader: catalytic converter, long pipe, big muffler high under the body, one outlet | huntley, patriot, sandking |
| `v8-open-headers` | Hot rod: eight short open pipes, no muffler | hotknife |
| `v8-open-single` | V8 buggy: collector and a short open pipe, no muffler, one outlet | bandito |
| `v8-pickup-dual` | V8 pickup: long pipe, one muffler, plain tailpipe, two outlets | duneride |
| `v8-pickup-single` | V8 pickup: long pipe, one muffler, plain tailpipe, one outlet | yosemite |
| `v8-race-dual` | V8 race car: collectors into side pipes, no muffler, two outlets | hotring, hotrina, hotrinb |
| `v8-sedan-single` | V8 sedan: catalytic converter, centre resonator, big rear muffler, one outlet | sentinel, admiral, emperor, copcarla, copcarsf, copcarvg, premier, taxi, tahoma, washing, elegant, tampa |
| `v8-sport-dual` | V8 sports car: catalytic converter, resonator, sports muffler, two outlets | club, alpha, buffalo, banshee |
| `v8-sport-single` | V8 sports car: catalytic converter, resonator, sports muffler, one outlet | zr350 |
| `v8-super-dual` | V8 supercar: catalytic converter, short pipe, wide muffler across the back, two outlets | infernus |
| `v8-super-single` | V8 supercar: catalytic converter, short pipe, wide muffler across the back, one outlet | comet |
| `v8-utility-single` | V8 work machine: a short pipe and one box muffler, one outlet | sweeper, tug |
| `v8-van-single` | V8 van: long pipe under the floor, one big muffler, one outlet | rumpo, burrito |
| `diesel-i3-farm-single` | Inline-three diesel farm machine: short muffler, upright pipe with a rain cap, one outlet | tractor, dozer |
| `diesel-i4-pickup-single` | Inline-four diesel pickup: long pipe, one muffler, plain tailpipe, one outlet | mesa, bobcat, sadler, sadlshit, walton |
| `diesel-i4-van-single` | Inline-four diesel van: long pipe under the floor, one big muffler, one outlet | copcarru, ambulan, pony, topfun, utility, enforcer, fbitruck |
| `diesel-i6-stack-single` | Inline-six diesel truck: big muffler behind the cab, tall chrome stack, one outlet | combine |
| `diesel-i6-truck-single` | Inline-six diesel truck or bus: long pipe, big box muffler, short tailpipe, one outlet | dft30, bus, coach |
| `diesel-v8-armour-single` | V8 diesel heavy machine: big muffler, short pipe through the body, one outlet | dumper, rhino |
| `diesel-v8-pickup-single` | V8 diesel pickup: long pipe, one muffler, plain tailpipe, one outlet | landstal |
| `diesel-v8-stack-dual` | V8 diesel truck: big muffler behind the cab, tall chrome stack, two outlets | linerun, petro |
| `diesel-v8-stack-single` | V8 diesel truck: big muffler behind the cab, tall chrome stack, one outlet | rdtrain, cement, trash, swatvan |
| `diesel-v8-truck-single` | V8 diesel truck or bus: long pipe, big box muffler, short tailpipe, one outlet | packer, flatbed, firetruk, firela, barracks, securica, benson |
| `diesel-v8-van-single` | V8 diesel van: long pipe under the floor, one big muffler, one outlet | picador, mule, boxville, boxburg, journey, newsvan, towtruck, moonbeam, mrwhoop, hotdog, yankee |

<!-- end -->

The format of a line is in [DATA_FORMAT.md](DATA_FORMAT.md#exhaustsjson).
