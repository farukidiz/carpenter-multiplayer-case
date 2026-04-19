\# Carpenter Multiplayer Case Study (UE 5.7)



\## Overview



This project is a small-scale multiplayer carpentry simulation developed in Unreal Engine 5.7 as part of a technical evaluation.



Players start with a shared budget and collaboratively fulfill incoming customer orders by:



\* Producing items using a carving machine

\* Painting items using color stations

\* Delivering completed items to the delivery point



The project focuses on gameplay systems, multiplayer synchronization, and clean code structure rather than visual fidelity.



\---



\## Core Systems



\### Interaction System



All interactable objects derive from a common base (`InteractableActor`).

Players use a unified interaction input (`E` key) to:



\* Pick up / drop items

\* Interact with machines

\* Apply colors

\* Deliver items



\---



\### Item System



`PickupItem` represents all interactable items in the game.



Items have:



\* Shape state (assigned during production)

\* Color state (applied via painting boxes)



Item state changes are replicated and visually updated on all clients.



\---



\### Carving Machine (Production System)



The carving machine is implemented as a \*\*state-driven system\*\*:



\* `Unoccupied`

\* `Selecting`

\* `ProductReady`



Players:



1\. Insert a raw item

2\. Select the desired shape via input

3\. Produce the final item



Selection state and output are synchronized across all players.



\---



\### Painting System



Painting boxes apply a predefined color to carried items.



\* Only shaped items can be painted

\* Color changes are replicated to all clients



\---



\### Delivery System



Players deliver items to the delivery point.



Reward logic:



\* Incorrect item → 0 reward

\* Correct shape, wrong color → 50% reward

\* Fully correct → 100% reward



Delivered items are removed and the next customer cycle begins.



\---



\### Customer System



Customers are managed via:



\* `CustomerManager` (spawning \& lifecycle)

\* `CustomerActor` (request + movement)



Each customer:



\* Requests a random item from a data table

\* Moves to a wait point

\* Receives delivery

\* Exits the scene



\---



\### Shared Budget System



The budget is a \*\*shared game state\*\*:



\* Stored in `GameState`

\* Replicated to all clients

\* Updated on successful delivery



UI listens to budget changes via event binding.



\---



\## Multiplayer Design



The project follows a \*\*server-authoritative model\*\*:



\* Gameplay decisions are handled on the server

\* Clients send interaction intent

\* Game state is synchronized via replication



\### Key Principles



\* Persistent state is handled using \*\*replicated properties\*\*

\* UI reacts to state changes via \*\*OnRep and delegates\*\*

\* RPCs are used for \*\*player intent\*\*, not for state synchronization

\* Minimal reliance on multicast events



\### Synchronized Systems



\* Carving machine selection

\* Item shape and color

\* Shared budget

\* Customer lifecycle



\---



\## Architecture



The project is organized with a modular structure:



\* `Character` → player input and interaction

\* `InteractableActor` → base interaction logic

\* `Derived Actors` → gameplay-specific behavior

\* `GameState` → shared multiplayer state

\* `PlayerController` → UI management

\* `CustomerManager / CustomerActor` → AI flow



This separation keeps gameplay logic, state management, and presentation loosely coupled.



\---



\## Controls



\* \*\*WASD\*\* → Movement

\* \*\*E\*\* → Interact / Pick up / Drop / Use

\* \*\*Directional Input (while selecting)\*\* → Change selection



\---



\## Technical Notes



\* Built with Unreal Engine 5.7

\* Tested in \*\*Listen Server mode (4 players)\*\*

\* Focused on gameplay logic, replication, and maintainable code structure

\* Blueprint is used for asset setup and UI, while core logic is implemented in C++



\---



\## How to Run



1\. Open the `.uproject` file with Unreal Engine 5.7

2\. Play using:



&#x20;  \* Net Mode: \*\*Listen Server\*\*

&#x20;  \* Number of Players: \*\*4\*\*

3\. Test interaction, production, painting, and delivery flow



\---



\## Notes



This project was developed as a technical case study with emphasis on:



\* Multiplayer consistency

\* Clean and readable code

\* Modular gameplay architecture



\---



