# Make a pack

A pack is a folder. Its name is what you write after `Pack=` in `RenewedEngine.ini`.

```
scripts\
  RenewedEngine.ini        Pack=My Pack
  RenewedEngine\
    Realistic\
    Vanilla\
    My Pack\
      engines.json         the engines
      exhausts.json        the exhausts
      vehicles.json        which car gets which engine
```

## In five steps

1. Copy the `Realistic` or `Vanilla` folder and give the copy your own name. Letters without accents, digits, spaces, dots and
   dashes are fine.
2. In the ini, write `Pack=` and that name.
3. Open `vehicles.json`, find a car, and change its `"engine"` to another name of `engines.json`. Start the game: it has the new sound.
4. Then change the engines themselves, or add some. [DATA_FORMAT.md](DATA_FORMAT.md) explains every value, and
   [AI_ENGINE_GUIDE.md](AI_ENGINE_GUIDE.md) helps an AI write an engine for you.
5. To share it, zip your folder. Players put it in `scripts\RenewedEngine\` and change `Pack=`.

## Change the number of gears

In the pack's `vehicles.json`, put a number in the car's `set`. The mod works out the ratios:

```json
"set": {"gears": 6}
```

Just for yourself, one line in the ini is enough: `bravura=6` under `[Gears]`.

## Cars added by a mod

A mod car that **replaces** one of the game (a new Sultan) needs nothing: it has the sound of the car it replaces.

A car that is **added** to the game, with its own name, keeps the game's sound until you give it an engine.

**1. Find its model name.** It is the name of its `.dff` file, and the second value of its line in the `.ide` file (or the
readme) of the car mod. Here, `mycar`:

```
612, mycar, mycar, car, SABRE, SABRE, null, ignore, 10, 0, 0, -1, 0.7, 0.7, 0
```

**2. Give it an engine.** Two ways:

- **Quick, for yourself:** one line in `RenewedEngine.ini`, under `[Vehicles]`. The engine names are in your pack's
  `engines.json`.

  ```ini
  [Vehicles]
  mycar=real-v8-5.6
  ```

- **Complete, for a pack you share:** a car in the pack's `vehicles.json`, inside `"vehicles"`. Only `engine` is needed. The
  exhaust and the gearbox are optional. Put a comma between two cars.

  ```json
  "mycar": {
    "engine": "real-v8-5.6",
    "exhaust": "v8-muscle-dual",
    "transmission": {"type": "driver", "style": "sporty"}
  },
  ```

**3. Start the game and get in.** If the sound is still the game's, open `RenewedEngine.log`:

- `no such car in the game: mycar`: the name is wrong, or the car mod is not installed.
- `no engine '...'` or `engine '...' not found`: the engine is not in the pack in use.

If the car can be tuned, its exhaust parts also change the sound, but only if its line is in the `data\carmods.dat` file of
the game's folder.

## Good to know

- **A small pack is fine.** A car that is not in your `vehicles.json` keeps the game's own sound.
- **The three files are needed.** If one is missing, Realistic is used instead.
- **It does not work?** Open `RenewedEngine.log`. It lists the packs found, the one in use, and the place of a mistake in a file.
- **Do not edit `Realistic` or `Vanilla`**: an update would replace your changes.
- A pack made from ours stays under the same license, AGPL-3.0: free to share and change, with the same rights for everybody.
