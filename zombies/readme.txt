Title: Quake 2 Zombies
----------------------
Inspired by Black Ops 1 and Black Ops 2 zombies
This mod combines aspects of both games while trying to also stay in line with the feeling of Quake 2.

Requirements:
----------------------
Quake 2 (Original Version)
Windows

Installation:
----------------------
Put the zombies folder into Steam\steamapps\common\Quake 2\
The zombies folder should contain gamex86.dll (the mod) and autoexec.cfg (sets up the E key).
Launch the game type in:
game zombies
Load the edge map (the map being used) by typing in:
map q2dm1
Note: the mod is played in single player mode. If you have played deathmatch before, type deathmatch 0 before loading the map.

Controls:
----------------------
Press E:
To buy perks, pack-a-punch your weapons, and pick up weapons from the mystery box.

F1:
Used to open up the help menu.

Esc:
Used to exit out of the intro and help menu.

Features:
----------------------
Rounds:
- Zombies (Berserkers) attack in rounds. Round 1 has 6 zombies, and every round adds 2 more.
- Zombies start with 100 health and gain 50 more every round.
- Up to 10 zombies can be alive at once. There is a 5 second break between rounds.
- A zombie that loses track of you for 15 seconds is respawned near you.
- If you die, it is game over.

Points:
- Every hit and every kill earns points. Headshots do double damage and earn more points.
- Spend points on perks and Pack-a-Punch.

Perks (walk up to a machine to see its cost, then press E to buy):
- Juggernog (red): raises your max health to 125.
- Quick Revive (cyan): when you would die, you come back with full health and a short time of invincibility, but you lose all your perks.
- Double Tap (orange): fire twice as fast and do double damage.
- Stamin-Up (yellow): lower gravity, so you jump higher.
- PhD Flopper (purple): no damage from your own explosions or from falling.

Powerups (zombies drop them at random, and they disappear after 30 seconds):
- Insta-Kill: every hit kills a zombie for 30 seconds.
- Double Points: earn double points for 30 seconds.
- Max Ammo: refills all of your ammo.
- Nuke: kills every zombie on the map and gives you 400 points.
- Death Machine: a chaingun with unlimited ammo for 30 seconds. Switching weapons ends it early.

Mystery Box:
- Zombies sometimes drop a Mystery Box. Press E on it to get a random weapon you do not already have.
- You can carry 2 guns. Taking a new gun replaces the one in your hands.

Pack-a-Punch:
- Press E at the Pack-a-Punch machine to upgrade the gun in your hands.
- Upgraded guns do more damage and get a new name. The upgraded 1911 fires explosive rounds.

Weapons (Quake 2 weapon -> Zombies weapon -> Pack-a-Punched name):
- Blaster -> 1911 (starting gun, unlimited ammo) -> Mustang no Sally
- New weapon -> Porter's Ray Gun -> Porter's MKII Ray Gun
- Shotgun -> Remington 870 MCS -> R870 Mechanical Cranium Splitter
- Super Shotgun -> Olympia -> Hades
- Machinegun -> M60 -> Slow Burn
- Grenade Launcher -> War Machine -> Dystopic Demolisher
- Rocket Launcher -> RPG -> Rocket Propelled Grievance
- Hyperblaster -> AK-47 -> Reznov's Revenge
- Railgun -> Thundergun -> Zeus Cannon
- BFG10K -> Apothicon Servant -> Arbgwaoth
- Chaingun -> Death Machine (powerup only)

HUD:
- The bottom left of the screen shows your points, the round number, the name of your gun (the upgraded name after Pack-a-Punch) and icons for the perks you own.
- Walking up to a machine shows a "Press E" prompt with its cost.

Building from source:
----------------------
Built using Proffesor Kehoe's library if you wish to edit this modification you must open the project in Visual Studio and build it as Release | Win32.
Then copy the new gamex86.dll from the game\release\ folder into Quake 2\zombies\. The game will not use it until it is copied there.
If you add a new .c file, add it to the Visual Studio project too, or the build will fail with a LNK2019 error.

Troubleshooting:
----------------------
At times my Windows Security would block the .dll stating it was not sure of where it was coming from.
What worked for me temporarily disabling my App & Browser control be careful of course when doing this as you may make yourself vulnerable to security risks on your network or device.

If the game loads but plays like normal Quake 2 (no zombies, no new HUD):
The game could not load zombies\gamex86.dll and quietly used the normal Quake 2 one instead. Make sure gamex86.dll is inside the zombies folder.
To check, type developer 1 in the console before loading the map, then look for the LoadLibrary line. It should say ./zombies/gamex86.dll, not ./baseq2/gamex86.dll.

If E does nothing:
Make sure autoexec.cfg is in the zombies folder and is not named autoexec.cfg.txt. Type bind e in the console, and it should say "buy". You can also type bind e buy yourself.

Credits:
----------------------
Built on the Quake 2 game source by idSoftware.
Perks, weapons, and powerup names are all inspired by Call of Duty Zombies.
Attained by Professor Kehoe's library.
The Quake 2 source code was released by id Software under the GNU General Public License (GPL) version 2. This mod's code is shared under the same license (see the license file included with the Quake 2 source code).