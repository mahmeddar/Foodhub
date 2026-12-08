# FoodHub — Online Food Ordering System
Programming Fundamentals project. C++11 core compiled to WebAssembly; HTML/CSS/JavaScript supply the browser interface and persistence bridge. No database or backend. The compiled WASM is included, so Vercel does not need a C++ compiler.

## Run locally
From this folder: `python -m http.server 8000`, then open http://localhost:8000. Alternatively use VS Code Live Server. Do not open index.html directly with file://.

## Deploy
Push all files in this folder to the root of a GitHub repository. Import the repository into Vercel, choose Other framework preset, leave build command empty, and use the repository root as output directory. Deploy.

## Admin demo
Username: `admin` / Password: `FoodHub123`. Three failed attempts per page load. Register a customer, order food, log out, then use admin to view the order.

## Scope and limitations
Data is stored in browser localStorage, not shared between browsers or devices. Clearing browser data resets the system. This is a classroom prototype, not a secure commercial service: passwords and fixed admin credentials are accessible locally, and client-side permissions can be bypassed. No real payments or delivery. Fixed limits: 100 foods, 100 customers, 100 orders, 40 distinct items per order, 99 units per food. Prices are whole PKR. Category illustrations are emoji rather than photographs. The original console text-file storage requirement is replaced by browser-local storage for this web version.

## Rebuild C++
With Clang and wasm-ld installed:
```
clang++ --target=wasm32 -std=c++11 -O2 -nostdlib -fno-builtin -Wl,--no-entry -Wl,--export-all -Wl,--export-memory core.cpp -o foodhub.wasm
```
The core uses fixed arrays, structures, functions, conditions, loops and character arrays. JavaScript handles DOM rendering, browser storage and UTF-8 conversion. Core smoke tested using Node WebAssembly; browser GUI and live deployment not verified.
