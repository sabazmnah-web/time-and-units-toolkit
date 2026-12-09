import { defineConfig } from "vite";
export default defineConfig({
  server: {
    port: 5173,
    proxy: {
      "/convert":   "http://localhost:8000",
      "/stopwatch": "http://localhost:8000",
      "/timer":     "http://localhost:8000",
      "/clock":     "http://localhost:8000",
      "/alarm":     "http://localhost:8000",
      "/ws": { target: "ws://localhost:8000", ws: true },
    },
  },
});
