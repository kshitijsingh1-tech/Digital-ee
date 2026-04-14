# Smart Home OS 🏠✨

A professional, global-access smart home dashboard powered by **Arduino**, **FastAPI**, and **React**.

## 🚀 Professional Architecture
- **Frontend:** Hosted on **Vercel** for 24/7 global accessibility.
- **Backend:** **FastAPI** Python hub running locally on your laptop.
- **Secure Tunnel:** **SSH-based persistence** (via Pinggy/Serveo) using your private keys.
- **Smart Logic:** Custom **PIR Gated Control**—devices only turn on when you're in the room!

## 🛠️ How to run (Local Hub)
1. Ensure your Arduino is plugged in.
2. Run the production launch script:
   ```powershell
   .\start_home.ps1
   ```
3. Copy the **Public URL** generated in the SSH window.
4. Update your Vercel `VITE_BACKEND_URL` environment variable if your hub has a new address.

## 📱 Mobile Access
Simply open your Vercel URL on any phone or tablet. The dashboard will automatically sync with your laptop via the secure SSH bridge.

---
*Created with ANTIGRAVITY*
