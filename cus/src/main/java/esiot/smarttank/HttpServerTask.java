package esiot.smarttank;

import com.google.gson.Gson;
import com.sun.net.httpserver.HttpExchange;
import com.sun.net.httpserver.HttpServer;

import java.io.*;
import java.net.InetSocketAddress;
import java.nio.charset.StandardCharsets;
import java.util.Arrays;
import java.util.HashMap;
import java.util.Map;

/**
 * HttpServerTask - exposes REST API for the DBS dashboard.
 *
 * Endpoints:
 *   GET  /api/status        → { level, valvePercent, state, history[] }
 *   POST /api/mode          → body: { "mode": "MANUAL"|"AUTOMATIC" }
 *   POST /api/valve         → body: { "percent": 0-100 }
 */
public class HttpServerTask extends Thread {

    private final CUS    cus;
    private final int    port;
    private final Gson   gson = new Gson();

    public HttpServerTask(CUS cus, int port) {
        this.cus  = cus;
        this.port = port;
        setDaemon(true);
    }

    @Override
    public void run() {
        try {
            HttpServer server = HttpServer.create(new InetSocketAddress(port), 0);

            // CORS + status
            server.createContext("/api/status", this::handleStatus);
            server.createContext("/api/mode",   this::handleMode);
            server.createContext("/api/valve",  this::handleValve);

            server.setExecutor(null);
            server.start();
            System.out.println("[HTTP] Server listening on port " + port);
        } catch (IOException e) {
            System.err.println("[HTTP] Failed to start: " + e.getMessage());
        }
    }

    // ── GET /api/status ──────────────────────────────────────────────────────
    private void handleStatus(HttpExchange ex) throws IOException {
        if (!ex.getRequestMethod().equals("GET")) { send(ex, 405, ""); return; }

        Map<String, Object> body = new HashMap<>();
        body.put("level",        cus.waterLevel);
        body.put("valvePercent", cus.valvePercent);
        body.put("state",        cus.state.name());
        body.put("history",      cus.getLevelHistory());

        sendJson(ex, 200, gson.toJson(body));
    }

    // ── POST /api/mode ───────────────────────────────────────────────────────
    private void handleMode(HttpExchange ex) throws IOException {
        if (!ex.getRequestMethod().equals("POST")) { send(ex, 405, ""); return; }
        String reqBody = readBody(ex);
        @SuppressWarnings("unchecked")
        Map<String, String> map = gson.fromJson(reqBody, Map.class);
        String mode = map.getOrDefault("mode", "");
        cus.onDashboardModeSwitch(mode);
        sendJson(ex, 200, "{\"ok\":true}");
    }

    // ── POST /api/valve ──────────────────────────────────────────────────────
    private void handleValve(HttpExchange ex) throws IOException {
        if (!ex.getRequestMethod().equals("POST")) { send(ex, 405, ""); return; }
        String reqBody = readBody(ex);
        @SuppressWarnings("unchecked")
        Map<String, Double> map = gson.fromJson(reqBody, Map.class);
        int percent = map.containsKey("percent") ? map.get("percent").intValue() : 0;
        cus.onDashboardValveSet(percent);
        sendJson(ex, 200, "{\"ok\":true}");
    }

    // ── Helpers ──────────────────────────────────────────────────────────────
    private void sendJson(HttpExchange ex, int code, String body) throws IOException {
        ex.getResponseHeaders().set("Content-Type", "application/json");
        ex.getResponseHeaders().set("Access-Control-Allow-Origin", "*");
        send(ex, code, body);
    }

    private void send(HttpExchange ex, int code, String body) throws IOException {
        byte[] bytes = body.getBytes(StandardCharsets.UTF_8);
        ex.sendResponseHeaders(code, bytes.length);
        try (OutputStream os = ex.getResponseBody()) { os.write(bytes); }
    }

    private String readBody(HttpExchange ex) throws IOException {
        try (InputStream is = ex.getRequestBody()) {
            return new String(is.readAllBytes(), StandardCharsets.UTF_8);
        }
    }
}
