# Smart Grain Guard — AI + IoT Grain Storage Platform

## Architecture
- `index.html`: Self-contained multi-route SPA (`/dashboard`, `/zones`, `/vision`, `/iot`, `/alerts`, `/dispatch`, `/analytics`, `/settings`) using Tailwind CSS, Chart.js, Web Serial API, and HTML5 Canvas HSV + connected-component image screening.
- `vercel.json`: SPA rewrite rules for direct route access/refresh and `Permissions-Policy` headers enabling `camera=(self)` and `serial=(self)` over HTTPS.
- `arduino/smart_grain_guard_arduino.ino`: Arduino Uno R3 firmware (9600 baud) for DHT11 (Pin 3), Resistive Moisture Probe (Pin A0), Red Indicator (Pin 4), and Green Indicator (Pin 5).

## Deploy to Vercel
1. Extract this archive into your GitHub repository root (replacing `index.html` and adding `vercel.json` and `arduino/`).
2. Commit and push to your Vercel-connected branch (`main`), OR run `vercel --prod` from the extracted folder.
