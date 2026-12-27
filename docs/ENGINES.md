# Engines

Each pack has its own engines, in `data/<pack>/engines.json`. The tables below are written from these files by
`tools/doc_tables.py`. For the other way round, car by car, see [VEHICLES.md](VEHICLES.md).

The engines are **GTA-style**: a real engine is only a reference for how an engine of that kind is built. None is named after a
real product.

Two cars with the same engine still differ: each has its own exhaust, gearbox and small changes in `vehicles.json`.

## Where the numbers come from

**In both packs**, `handling.cfg` decides the fuel: petrol or diesel. It also gives the car's top speed and acceleration. The
torque curve sets how the revs climb and when the gears change. It only pushes the car with `[RealisticGearbox]`.

**Realistic**: what would this car have in real life? Its engine follows the real car it looks like: bore, stroke, compression, peak
torque, idle, redline, turbo or supercharger. When `handling.cfg` says diesel and the real car had none, it gets a diesel of
the same period.

**Vanilla** (work in progress):

- the layout is the engine modelled in the game's car. When none is modelled, it follows the cars with the same original
  sound;
- the revs and the tone come from measurements of the original sounds. The `voice` of each engine holds that tone. The
  original game has one sound for many cars, so the engines are named after these families (`van-sedan-v8`);
- no petrol engine has a turbo;
- no sample of the game is used.

## Realistic

The engines without `real-` in their name were first written for the game's cars, before the packs. Their basis is
[further down](#engines-written-for-the-games-cars).

<!-- table: Realistic -->

| Engine | What it is | Fuel | Idle | Redline | Cars |
|---|---|---|---|---|---|
| `real-s-i3-0.7` | 0.7 inline-three, garden tractor | petrol | 1400 | 3700 | mower |
| `real-i4-2.0-turbo-coupe` | 2.0 turbo inline-four, front-drive coupe | petrol | 800 | 7200 | uranus |
| `real-i4-2.0-turbo-hatch` | 2.0 turbo inline-four with four throttles, rally hatch | petrol | 900 | 7500 | flash |
| `real-i4-1.8-gti` | 1.8 inline-four, European hot hatch | petrol | 850 | 6500 | club |
| `real-i4-1.6-sport` | 1.6 16-valve inline-four, light Japanese hatch | petrol | 800 | 7200 | blistac |
| `real-i4-2.2-wagon` | 2.2 16-valve inline-four, Japanese wagon | petrol | 750 | 6500 | stratum |
| `real-i4-2.5-pushrod` | 2.5 pushrod inline-four, American compact | petrol | 750 | 5200 | bravura |
| `real-i4-1.8-twin-carb` | 1.8 12-valve inline-four, twin carburettors, Japanese coupe | petrol | 800 | 6500 | previon |
| `real-i4-2.0-sedan` | 2.0 16-valve inline-four, Japanese sedan | petrol | 720 | 6200 | primo |
| `real-i4-2.2-economy` | 2.2 inline-four, economy car | petrol | 780 | 5700 | manana |
| `real-s-i4-1.3` | 1.3 governed inline-four, street sweeper | petrol | 850 | 3000 | sweeper |
| `real-s-i4-2.3` | 2.3 governed inline-four, airport tug | petrol | 750 | 3200 | tug |
| `i4-rally-turbo` | 2.0 turbo flat-four, rally | petrol | 850 | 7500 | sultan |
| `flat4-aircooled` | 1.6-2.0 air-cooled flat-four | petrol | 850 | 4800 | bfinject, bandito, camper |
| `real-v6-3.0-vtec` | 3.0 high-revving V6, Japanese mid-engined car | petrol | 800 | 8000 | infernus |
| `real-f6-3.0-aircooled` | 3.0 air-cooled flat-six, German sports car | petrol | 900 | 6800 | comet |
| `real-i6-3.0-twin-turbo` | 3.0 twin-turbo inline-six, Japanese coupe | petrol | 700 | 7000 | jester |
| `real-v6-3.0-twin-turbo` | 3.0 twin-turbo V6, heavy grand tourer | petrol | 750 | 7000 | alpha |
| `real-v6-3.1` | 3.1 60-degree V6, front-drive coupe and sedan | petrol | 700 | 5600 | cadrona, sunrise |
| `real-v6-3.0-sedan` | 3.0 60-degree V6, family sedan | petrol | 680 | 5500 | intruder |
| `real-v6-3.8` | 3.8 90-degree V6, large front-drive car | petrol | 650 | 5000 | fortune, nebula, solair |
| `real-v6-3.8-coupe` | 3.8 90-degree V6 with a carburettor, coupe of the 80s | petrol | 650 | 4700 | majestic |
| `real-v6-3.3` | 3.3 60-degree V6, front-drive sedan | petrol | 700 | 5500 | willard |
| `real-v6-3.0-dohc` | 3.0 24-valve V6, Japanese executive sedan | petrol | 680 | 6700 | merit |
| `real-v6-3.9-van` | 3.9 90-degree V6, van | petrol | 700 | 4800 | rumpo |
| `real-v6-3.0-raid` | 3.0 V6, desert raid car | petrol | 950 | 6500 | sandking |
| `real-i6-3.8-wagon` | 3.8 inline-six, wagon of the 60s | petrol | 550 | 4800 | peren |
| `real-i6-4.1-cab` | 4.1 inline-six, cab | petrol | 550 | 4400 | cabbie |
| `real-i6-4.2-dohc` | 4.2 long-stroke twin-cam inline-six, British roadster | petrol | 700 | 5600 | windsor |
| `real-i6-3.4-sedan` | 3.4 inline-six, German sports sedan | petrol | 700 | 6300 | sentinel |
| `real-i6-2.8-sedan` | 2.8 twin-cam inline-six, German sedan of the 70s | petrol | 750 | 6500 | admiral |
| `real-i6-2.5-sedan` | 2.5 inline-six, compact German sedan | petrol | 750 | 6500 | vincent |
| `i6-turbo-sport` | 2.6 twin-turbo inline-six, GT coupe | petrol | 850 | 7500 | elegy |
| `v6-turbo-sport` | 3.0 twin-turbo V6, sport coupe | petrol | 800 | 7000 | euros |
| `real-v8-4.2-flathead` | 4.2 side-valve V8 of the late 40s | petrol | 550 | 3900 | hermes |
| `real-v8-5.7-flathead` | 5.7 side-valve luxury V8 of the 40s | petrol | 480 | 3700 | broadway |
| `real-v8-3.6-flathead-rod` | 3.6 side-valve V8, hot rod | petrol | 650 | 4700 | hustler |
| `real-v8-4.6-smallblock` | 4.6 small-block V8 of the late 50s | petrol | 600 | 5000 | oceanic, tornado, blade |
| `real-v8-5.7-w` | 5.7 big-block V8 with angled heads, about 1960 | petrol | 650 | 5200 | voodoo |
| `real-v8-5.4` | 5.4 small-block V8 of the mid 60s | petrol | 650 | 5400 | savanna |
| `real-v8-5.9-bigblock` | 5.9 big-block V8 of the early 60s | petrol | 580 | 4900 | glendale, glenshit |
| `real-v8-7.0-stock` | 7.0 big-block V8, open pipes, demolition car | petrol | 800 | 5800 | bloodra |
| `real-v8-5.7-rocket` | 5.7 V8 of the late 60s, mid-size coupe | petrol | 680 | 5200 | clover |
| `real-v8-7.5-rocket` | 7.5 long-stroke big-block V8, muscle car | petrol | 750 | 5500 | sabre |
| `real-v8-6.5` | 6.5 big-block V8, pony car | petrol | 780 | 5800 | stallion |
| `real-v8-5.6` | 5.6 high-winding small-block V8, compact muscle car | petrol | 800 | 6000 | tampa |
| `real-v8-5.7-coupe` | 5.7 small-block V8, personal coupe of the 70s | petrol | 620 | 5000 | buccanee |
| `real-v8-6.6-pony` | 6.6 V8, wide pony car of the late 70s | petrol | 720 | 5200 | phoenix |
| `real-v8-5.7-tpi` | 5.7 V8 with long intake runners, pony car of the 80s | petrol | 700 | 5400 | buffalo |
| `real-v8-5.7-sedan` | 5.7 V8 of the early 90s, large sedan and police car | petrol | 650 | 5600 | copcarla, copcarsf, copcarvg, premier, elegant |
| `real-v8-5.0-taxi` | 5.0 V8, large sedan, tired | petrol | 620 | 4900 | taxi, tahoma |
| `real-v8-5.0-wagon` | 5.0 low-revving V8, wagon and hearse | petrol | 560 | 4200 | regina, romero |
| `real-v8-5.2` | 5.2 V8, sedan and van | petrol | 650 | 4500 | greenwoo, burrito |
| `real-v8-8.2-luxury` | 8.2 V8, huge coupe of the 70s | petrol | 580 | 4300 | esperant |
| `real-v8-7.5-luxury` | 7.5 V8, luxury coupe of the 70s | petrol | 580 | 4500 | remingtn |
| `real-v8-6.6-luxury` | 6.6 V8, personal luxury coupe of the 70s | petrol | 580 | 4400 | virgo |
| `real-v8-5.0-luxury` | 5.0 V8, luxury sedan of the 80s | petrol | 650 | 4800 | washing |
| `real-v8-4.6-ohc` | 4.6 overhead-cam V8, limousine | petrol | 620 | 5400 | stretch |
| `real-v8-7.4-truck` | 7.4 big-block V8, heavy pickup | petrol | 620 | 4400 | yosemite |
| `real-v8-5.7-custom` | 5.7 V8, custom pickup with headers | petrol | 750 | 5600 | slamvan |
| `real-v8-8.8-rally` | 8.8 petrol truck V8, tuned for the desert | petrol | 650 | 4200 | duneride |
| `real-v8-3.9-offroad` | 3.9 aluminium V8, luxury off-roader | petrol | 700 | 5400 | huntley |
| `real-v8-3.8-roadster` | 3.8 overhead-cam V8, European roadster | petrol | 700 | 6000 | feltzer |
| `real-v8-4.5-dohc` | 4.5 twin-cam V8, Japanese luxury sedan | petrol | 680 | 6900 | emperor |
| `real-v8-6.75-luxury` | 6.75 V8, hand-built British limousine, whisper quiet | petrol | 560 | 4500 | stafford |
| `real-v8-2.9-twin-turbo` | 2.9 twin-turbo V8 with a flat crank, Italian supercar | petrol | 1000 | 7750 | turismo |
| `real-v8-4.0-twin-turbo` | 4.0 twin-turbo V8, Japanese endurance car | petrol | 800 | 6800 | supergt |
| `real-v8-5.4-supercharged` | 5.4 supercharged V8, American supercar | petrol | 850 | 6800 | bullet |
| `v8-hotrod-blown` | 6.4 supercharged Hemi V8, hot rod, zoomie headers | petrol | 1000 | 6600 | hotknife |
| `v8-monster` | 9.0 supercharged methanol big-block V8, monster truck | petrol | 1300 | 6800 | monster, monstera, monsterb |
| `v8-race` | 5.9 V8, oval racer | petrol | 1100 | 8500 | hotring, hotrina, hotrinb |
| `v8-truck` | 5.7 V8, pickup and 4x4 | petrol | 650 | 5000 | fbiranch, patriot, rancher, rnchlure |
| `v10-sport` | 8.0 V10, big-bore sports car | petrol | 750 | 6000 | banshee |
| `real-f12-4.9` | 4.9 flat-twelve, Italian supercar | petrol | 900 | 6800 | cheetah |
| `rotary-turbo` | 1.3 twin-rotor rotary, sequential twin turbo | petrol | 1000 | 8000 | zr350 |
| `real-d-i4-2.1-turbo` | 2.1 turbo-diesel inline-four, off-roader | diesel | 780 | 4300 | landstal |
| `real-d-i4-2.4` | 2.4 diesel inline-four, small off-roader | diesel | 720 | 4200 | mesa |
| `real-d-i4-2.4-pickup` | 2.4 diesel inline-four, compact pickup | diesel | 750 | 4500 | bobcat |
| `real-d-i4-2.5-di` | 2.5 direct-injection diesel inline-four, ice-cream van | diesel | 780 | 4300 | mrwhoop |
| `real-d-i4-3.6` | 3.6 diesel inline-four, light truck | diesel | 680 | 3700 | mule |
| `real-d-i4-3.9` | 3.9 diesel inline-four, old pickup | diesel | 620 | 3100 | walton |
| `real-d-i4-4.2-tractor` | 4.2 diesel inline-four, tractor | diesel | 600 | 2400 | tractor |
| `real-d-v6-4.3` | 4.3 diesel V6, minivan | diesel | 680 | 3900 | moonbeam |
| `real-d-i6-3.2` | 3.2 diesel inline-six, pickup | diesel | 680 | 4000 | sadler, sadlshit |
| `real-d-i6-5.9-turbo` | 5.9 turbo-diesel inline-six, armoured van | diesel | 750 | 2800 | securica, fbitruck |
| `real-d-i6-7.5` | 7.5 diesel inline-six, cab-over truck | diesel | 600 | 3000 | dft30 |
| `real-d-i6-7.6-turbo` | 7.6 turbo-diesel inline-six, medium truck | diesel | 650 | 2700 | cement, yankee, combine |
| `real-d-i6-11-turbo` | 11.0 turbo-diesel inline-six, tanker truck | diesel | 600 | 2100 | petro |
| `real-d-i6-14-turbo` | 14.0 turbo-diesel inline-six, long-nose truck | diesel | 600 | 2200 | linerun, rdtrain, flatbed |
| `real-d-i6-14` | 14.0 naturally aspirated diesel inline-six, army truck | diesel | 620 | 2250 | barracks |
| `real-d-i6-14.6-turbo` | 14.6 turbo-diesel inline-six, car carrier and wheel dozer | diesel | 600 | 2150 | packer, dozer |
| `real-d-v8-7.3` | 7.3 naturally aspirated diesel V8, van | diesel | 680 | 3500 | ambulan, pony, newsvan, topfun, hotdog |
| `real-d-v8-6.2` | 6.2 naturally aspirated diesel V8, step van and tow truck | diesel | 650 | 3700 | copcarru, boxville, boxburg, journey, towtruck |
| `real-d-v8-6.5-turbo` | 6.5 turbo-diesel V8, work truck | diesel | 680 | 3600 | utility |
| `real-d-v8-5.7` | 5.7 diesel V8 made from a petrol one, car pickup | diesel | 650 | 3700 | picador |
| `real-d-v8-8.3` | 8.3 diesel V8, armoured carrier | diesel | 650 | 3500 | swatvan |
| `real-d-v8-10.4` | 10.4 diesel V8, heavy city truck | diesel | 620 | 2950 | trash, enforcer, benson |
| `real-d-v12-27` | 27.0 turbo-diesel V12, mining truck | diesel | 650 | 2150 | dumper |
| `real-d-2t-v6-9.0` | 9.0 two-stroke diesel V6, blower and turbo, coach | diesel | 550 | 2250 | coach |
| `v12-diesel-tank` | 46 L twin-turbo diesel V12, tank | diesel | 700 | 2600 | rhino |
| `real-d-2t-v8-9.3` | 9.3 two-stroke diesel V8 with a blower, coach of the 70s | diesel | 500 | 2250 | bus |
| `real-d-2t-v8-12` | 12.1 two-stroke diesel V8, blower and turbo, fire engine | diesel | 600 | 2300 | firetruk, firela |
| `real-b-2t-100` | 100 cc two-stroke single, racing kart | petrol | 2600 | 11500 | kart |
| `real-b-2t-250` | 250 cc two-stroke single, trail bike | petrol | 1500 | 8800 | sanchez |
| `real-b-4t-125` | 125 cc four-stroke single, small quad | petrol | 1500 | 8500 | quad |
| `single-2t-scooter` | 50 cc single-cylinder two-stroke, scooter | petrol | 2000 | 8500 | faggio, pizzaboy |
| `real-b-v2-1200` | 1.2 V-twin of the 50s, chopper | petrol | 800 | 5200 | freeway |
| `real-b-v2-1340` | 1.3 V-twin, touring bike | petrol | 900 | 5400 | wayfarer |
| `real-b-i4-900` | 0.9 inline-four, light sports bike | petrol | 1200 | 11200 | fcr900 |
| `real-b-i4-1000-air` | 1.0 air-cooled inline-four, police bike | petrol | 1050 | 9000 | copbike |
| `i4-bike` | 600 cc inline-four, sport bike | petrol | 1300 | 13000 | pcj600 |
| `i4-bike-400` | 400 cc inline-four, small sport bike | petrol | 1300 | 14000 | bf400 |
| `2t-race-bike` | 500 cc two-stroke V4, Grand Prix bike | petrol | 1900 | 12500 | nrg500 |

<!-- end -->

## Vanilla

<!-- table: Vanilla -->

| Engine | What it is | Fuel | Idle | Redline | Cars |
|---|---|---|---|---|---|
| `small-petrol` | small utility petrol engine, 462 cc | petrol | 1200 | 4500 | kart, mower |
| `van-compact-i4` | inline-four, compact family, 1.6 L | petrol | 750 | 5400 | bravura, previon, uranus, elegy |
| `van-worn-i4` | inline-four, worn family, 1.6 L | petrol | 600 | 3200 | manana, peren |
| `van-hotrod-f4` | flat-four, hotrod family, 1.6 L | petrol | 800 | 4600 | bfinject |
| `van-worn-diesel-f4` | flat-four, worn diesel family, 1.6 L | petrol | 800 | 4600 | camper |
| `van-offroad-i4` | inline-four, offroad family, 1.6 L | petrol | 650 | 4500 | fbiranch, rancher, rnchlure |
| `van-coupe-i4` | inline-four, coupe family, 2.0 L | petrol | 700 | 5300 | blistac, flash, jester |
| `van-super-i4` | inline-four, super family, 2.0 L | petrol | 900 | 7300 | supergt |
| `van-family-i4` | inline-four, family family, 1.6 L | petrol | 600 | 3600 | intruder, sunrise, vincent |
| `van-sedan-i4` | inline-four, sedan family, 2.0 L | petrol | 750 | 6600 | sultan, stratum, stafford |
| `van-race-i4` | inline-four, race family, 2.0 L | petrol | 800 | 4800 | phoenix |
| `van-super-v6` | V6, super family, 3.5 L | petrol | 900 | 7300 | turismo |
| `van-old-v6` | V6, old family, 3.5 L | petrol | 650 | 4700 | bullet |
| `van-sport-v8` | V8, sport family, 5.7 L | petrol | 800 | 6000 | alpha, buffalo, hotring, hotrina, infernus |
| `van-sedan-v8` | V8, sedan family, 4.6 L | petrol | 750 | 5300 | sentinel, admiral, emperor, copcarla, copcarsf, copcarvg, premier, taxi, elegant, stretch |
| `van-muscle-v8` | V8, muscle family, 7.0 L | petrol | 650 | 3300 | voodoo, stallion, sabre, buccanee, blade, clover, savanna |
| `van-coupe-v8` | V8, coupe family, 4.6 L | petrol | 700 | 5300 | club, esperant, majestic, tahoma, feltzer |
| `van-worn-v8` | V8, worn family, 6.6 L | petrol | 600 | 3200 | greenwoo, regina, romero, virgo, washing, tampa |
| `van-super-v8` | V8, super family, 5.7 L | petrol | 900 | 7300 | banshee, comet |
| `van-hotrod-blown` | blown V8, hotrod family, 6.4 L | petrol | 850 | 5200 | hotknife |
| `van-family-v8` | V8, family family, 6.6 L | petrol | 600 | 3600 | cabbie, fortune, willard, yosemite |
| `van-work-petrol-v8` | V8, worn diesel family, petrol, 5.7 L | petrol | 650 | 3600 | rumpo |
| `van-monster-v8` | V8, monster family, 7.0 L | petrol | 700 | 4000 | bloodra, monster, monstera, monsterb |
| `van-compact-v8` | V8, compact family, 4.6 L | petrol | 750 | 5400 | cadrona, primo, zr350, euros, merit, nebula, solair |
| `van-old-v8` | V8, old family, 6.6 L | petrol | 650 | 4700 | glendale, glenshit, oceanic, tornado |
| `van-offroad-v8` | V8, offroad family, 5.7 L | petrol | 650 | 4500 | huntley, patriot, sandking |
| `van-cruiser-v8` | V8, cruiser family, 6.6 L | petrol | 550 | 3100 | hermes, remingtn, broadway |
| `van-van-petrol-v8` | V8, van family, petrol, 5.7 L | petrol | 650 | 4000 | burrito |
| `van-race-v8` | V8, race family, 5.7 L | petrol | 800 | 4800 | hotrinb, windsor |
| `van-hotrod-v8` | V8, hotrod family, 7.0 L | petrol | 750 | 4900 | hustler, slamvan |
| `van-buggy-v8` | V8, buggy family, 5.7 L | petrol | 900 | 6000 | bandito |
| `van-heavy-petrol-v8` | V8, heavy family, petrol, 5.7 L | petrol | 650 | 3600 | duneride |
| `van-tug-v8` | V8, tug family, 6.6 L | petrol | 600 | 3000 | sweeper, tug |
| `van-super-v10` | V10, super family, 8.0 L | petrol | 900 | 7300 | cheetah |
| `van-farm-i3` | inline-three diesel, farm family, 3.0 L | diesel | 600 | 2600 | tractor, dozer |
| `van-van-i4` | inline-four, van family, 2.5 L | diesel | 650 | 4000 | ambulan, pony, topfun, utility |
| `van-worn-diesel-i4` | inline-four, worn family, diesel, 2.5 L | diesel | 650 | 3200 | bobcat, sadler, sadlshit |
| `van-heavy-i4` | inline-four, heavy family, 2.5 L | diesel | 600 | 3000 | enforcer, fbitruck |
| `van-farm-i4` | inline-four, farm family, 2.5 L | diesel | 650 | 3000 | walton |
| `van-compact-diesel-i4` | inline-four, compact family, diesel, 2.5 L | diesel | 750 | 4300 | mesa |
| `van-offroad-diesel-i4` | inline-four, offroad family, diesel, 2.5 L | diesel | 650 | 4300 | copcarru |
| `van-coach-i6` | inline-six, coach family, 11.9 L | diesel | 550 | 2600 | dft30, bus, coach |
| `van-combine-i6` | inline-six, combine family, 11.9 L | diesel | 550 | 2600 | combine |
| `van-offroad-diesel-v8` | V8, offroad family, diesel, 6.5 L | diesel | 650 | 3800 | landstal |
| `van-big-rig-v8` | V8, big rig family, 14.7 L | diesel | 550 | 2400 | linerun, rdtrain, petro, packer, cement, firetruk, firela, dumper, benson, rhino |
| `van-heavy-v8` | V8, heavy family, 9.8 L | diesel | 600 | 3000 | flatbed, trash, barracks, swatvan |
| `van-van-v8` | V8, van family, 6.5 L | diesel | 650 | 4000 | mule, boxburg, journey, newsvan, towtruck, securica |
| `van-worn-diesel-v8` | V8, worn diesel family, 6.5 L | diesel | 650 | 3200 | boxville, moonbeam, mrwhoop, hotdog, yankee |
| `van-family-diesel-v8` | V8, family family, diesel, 6.5 L | diesel | 650 | 3600 | picador |
| `van-scooter-1` | scooter single, scooter family, 49 cc | petrol | 2000 | 8500 | faggio, pizzaboy |
| `van-dirt-1` | single, dirt family, 400 cc | petrol | 1400 | 7600 | sanchez, quad |
| `van-bike-chopper-v2` | V-twin, bike chopper family, 1.6 L | petrol | 800 | 4600 | freeway |
| `van-bike-i3` | inline-three, bike family, 748 cc | petrol | 1200 | 8800 | pcj600 |
| `van-bike-fcr-v4` | V4, bike fcr family, 895 cc | petrol | 1200 | 9000 | fcr900 |
| `van-bike-v4` | V4, bike family, 895 cc | petrol | 1300 | 9500 | nrg500 |
| `van-bike-road-i4` | inline-four, bike road family, 1.0 L | petrol | 1000 | 6400 | copbike, wayfarer |
| `van-bike-i4` | inline-four, bike family, 400 cc | petrol | 1200 | 10500 | bf400 |

<!-- end -->

These vehicles keep the game's sound in both packs: baggage, caddy and forklift (electric), rcbandit, rctiger and rccam (toys).
Boats, planes, helicopters and trains are not in the scope of the mod.

## How the layouts are written

The synth has these manifold layouts: `4-2-1`, `4-1`, `4-1-turbo`, `3-1x2`, `3-1x2-turbo`, `rotary-turbo`, `zoomies` and
`chambers`. Each cylinder fires into its own pipe, and `exhaustBanks` (in firing order) says which bank's collector that pipe
joins.

- **Cross-plane V8** (most of them): `3-1x2` with 8 cylinders, firing 1-8-4-3-6-5-7-2 and banks `[0, 1, 1, 0, 1, 0, 0, 1]`. Each
  bank gets its pulses at uneven intervals (90, 180 and 270 degrees): this is the V8 burble.
- **Flat-plane V8, V10, V12, flat-six**: the banks alternate evenly (`[0, 1, 0, 1, ...]`). Each bank gets even pulses: a howl
  instead of a burble.
- **Twin turbo**: `3-1x2-turbo` puts one turbo on each bank, with `turboParallel: true`.
- **Air-cooled**: `acoustics.fan {ratio, blades}`, whose whirr follows the revs, and `soundTone.elecFan: 0`.
- **Supercharger**: `acoustics.blower {ratio, lobes, gain}`. The torque curve carries the boost: a blower has no lag.
- **Two-stroke**: `engineType: "2-stroke"`, one firing per turn, with the `chambers` layout for expansion chambers.
- **Two-stroke diesel**: `engineType: "diesel"` with twice its cylinders, since it fires at every turn.
- **Uneven firing**: `acoustics.fireAt`, in degrees. A 45-degree V-twin fires at 0 and 315: the "potato-potato".
- **Open pipes**: `zoomies`, one pipe per cylinder, no line and no muffler.

## Engines written for the game's cars

These came first. They follow the game's own data and a class of real engines, not one real car.

- `i4-rally-turbo` (Sultan): 1400 kg, acceleration 28, four-wheel drive. A 2.0 L turbo flat-four of a late 90s rally car, with
  unequal-length headers into one turbo: the rumble. Boost from 2500 rpm, no relief valve: it flutters.
- `rotary-turbo` (ZR-350): a 90s twin-rotor with two sequential turbos. A choppy idle, a smooth buzz up to 8000 rpm, the second
  turbo above 4500 rpm. It keeps fuel on the overrun and a third of its faces misfire: it crackles on a lift.
- `i6-turbo-sport` (Elegy): a 90s Japanese twin-turbo straight-six, three cylinders per turbo. A smooth howl to 7500 rpm and a
  flutter on a lift.
- `v6-turbo-sport` (Euros): a 90s 60-degree V6, one turbo per bank. A hard growl to 7000 rpm.
- `flat4-aircooled` (BF Injection, Bandito, Camper): an air-cooled boxer at the back, with a belt-driven fan. The two buggies have
  an open stinger.
- `v8-truck` (Rancher, Patriot, FBI Rancher): a truck small-block with cast log manifolds, a mild cam, a heavy flywheel and a long
  single pipe. A low rumble that never screams.
- `v8-race` (the Hotrings): a 5.9 L oval-track small-block, equal-length headers into side pipes with no muffler, 8500 rpm. The
  three cars differ by their pipes.
- `v8-monster` (the Monsters): 9.0 L on methanol, a big Roots blower under a scoop, a long race cam, a lumpy 1300 rpm idle, eight open
  zoomies pointing up, a two-speed automatic, and an ignition-cut limiter that sends raw fuel into the pipes.
- `v8-hotrod-blown` (Hotknife): a blown 6.4 L Hemi in the open, a long cam and four short chrome pipes on each side. No
  collector and no muffler: every pulse comes out on its own, and is heard from the sides (`exhaustAt`).
- `v10-sport` (Banshee): a 90s 8.0 L pushrod V10 in a roadster, huge torque low down, 6000 rpm, short side pipes. A hoarse, uneven
  bark.
- `v12-diesel-tank` (Rhino): a 46 L tank diesel with two turbos, 2600 rpm, a short pipe into an armoured grille.
- `i4-bike` (PCJ-600) and `i4-bike-400` (BF-400): 90s sport fours. The small one has gear-driven camshafts and screams to 14000 rpm.
- `2t-race-bike` (NRG-500): a Grand Prix two-stroke V4. Its four cylinders fire within 94 degrees of each turn, as the "big bang"
  engines did, into four expansion chambers.
- `single-2t-scooter` (Faggio, Pizzaboy): 50 cc with a belt CVT: a "ring-ding" that holds its note while the scooter gathers
  speed.

To write a new one, see [AI_ENGINE_GUIDE.md](AI_ENGINE_GUIDE.md).
