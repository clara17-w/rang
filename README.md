# RANG Boutique

RANG is a small, server-backed boutique storefront. It includes a tracked webcam garment preview, Gemini-powered bargaining and catalog-photo assistance, owner-managed products and price floors, and a private owner order inbox.

## Run locally

1. Install Node.js 20.6 or newer.
2. Copy `.env.example` to `.env`.
3. Set a strong `OWNER_PASSWORD` and add a Gemini API key from Google AI Studio. Set the shop contact phone/email if customers should be able to request the owner. `GEMINI_DAILY_REQUEST_LIMIT` caps billable Gemini calls per server/day; each response is token-capped and chat/image requests are rate-limited.
4. Run `npm start` and open <http://localhost:3000>.

The Gemini key and owner password stay on the server. Do not publish `.env` or `data/store.json`. Product data and customer orders are stored in `data/store.json` on this server; keep backups and use HTTPS before exposing the app publicly.

The AR preview uses MediaPipe pose tracking from a CDN and needs camera permission on `localhost` or HTTPS. It follows torso position and angle, but is a visual approximation—not a photorealistic cloth simulation. Realistic fit and drape require a fitted 3D garment asset for every catalog product.

Orders are recorded in the owner's authenticated inbox. This starter does not send email/SMS, process payments, or calculate shipping. Add those providers before using it as a live shop.
