package esiot.smarttank;

import org.eclipse.paho.client.mqttv3.*;
import org.eclipse.paho.client.mqttv3.persist.MemoryPersistence;

/**
 * CUS - Control Unit Subsystem
 *
 * FSM states (system):
 *   AUTOMATIC   – system nominal, CUS controls valve by L1/L2 thresholds
 *   MANUAL      – operator controls valve via WCS potentiometer or DBS widget
 *   UNCONNECTED – TMS not sending data for > T2 ms; valve closed
 *
 * Thresholds (tunable):
 *   L1 = 50%   – open valve at 50% if level > L1 for > T1 ms
 *   L2 = 80%   – open valve at 100% immediately if level > L2
 *   T1 = 5000  ms
 *   T2 = 10000 ms
 *   F  = 1     Hz (sampling from TMS)
 *   N  = 20    (last N measurements kept for DBS)
 */
public class CUS {

    // ── Thresholds ──────────────────────────────────────────────────────────
    static final double L1 = 50.0;
    static final double L2 = 80.0;
    static final long   T1 = 5_000;   // ms before opening at 50% when > L1
    static final long   T2 = 10_000;  // ms without data before UNCONNECTED
    static final int    N  = 20;      // measurements kept for graph

    // ── MQTT ────────────────────────────────────────────────────────────────
    static final String MQTT_BROKER      = "tcp://broker.hivemq.com:1883";
    static final String MQTT_TOPIC_LEVEL = "smarttank/level";
    static final String MQTT_CLIENT_ID   = "CUS_PC";

    // ── HTTP ────────────────────────────────────────────────────────────────
    static final int HTTP_PORT = 8080;

    // ── System state ─────────────────────────────────────────────────────────
    enum SystemState { AUTOMATIC, MANUAL, UNCONNECTED }

    volatile SystemState state       = SystemState.AUTOMATIC;
    volatile double      waterLevel  = 0.0;       // latest reading %
    volatile int         valvePercent = 0;
    volatile long        lastMsgTime  = 0;
    volatile long        aboveL1Since = -1;       // timestamp when level first exceeded L1

    // Circular buffer of last N readings
    final double[] levelHistory = new double[N];
    int historyIdx = 0;
    int historyCount = 0;

    // ── Subsystem handles ────────────────────────────────────────────────────
    SerialComm   serial;
    HttpServerTask httpServer;
    MqttClient   mqttClient;

    // ── Entry point ──────────────────────────────────────────────────────────
    public static void main(String[] args) throws Exception {
        new CUS().run();
    }

    void run() throws Exception {
        System.out.println("CUS starting...");

        // Start serial communication with WCS
        serial = new SerialComm(this);
        serial.start();

        // Start HTTP server for DBS
        httpServer = new HttpServerTask(this, HTTP_PORT);
        httpServer.start();

        // Connect MQTT (TMS)
        connectMQTT();

        // Main FSM loop
        while (true) {
            long now = System.currentTimeMillis();

            // Check T2 timeout → UNCONNECTED
            if (lastMsgTime > 0 && (now - lastMsgTime) > T2) {
                if (state != SystemState.UNCONNECTED) {
                    System.out.println("[CUS] TMS timeout → UNCONNECTED");
                    setState(SystemState.UNCONNECTED);
                }
            }

            // Apply policy only in AUTOMATIC mode
            if (state == SystemState.AUTOMATIC) {
                applyPolicy(now);
            } else if (state == SystemState.UNCONNECTED) {
                // Close valve when unconnected
                setValve(0);
            }
            // MANUAL: valve controlled by WCS/DBS, do not override

            // Send valve command to WCS
            serial.sendValveCommand(valvePercent);
            serial.sendModeCommand(state.name());

            Thread.sleep(500);
        }
    }

    void applyPolicy(long now) {
        if (waterLevel >= L2) {
            // Immediate full open
            setValve(100);
            aboveL1Since = -1;
        } else if (waterLevel >= L1) {
            // Start timer for T1
            if (aboveL1Since < 0) aboveL1Since = now;
            if ((now - aboveL1Since) >= T1) {
                setValve(50);
            }
        } else {
            // Below L1: close valve and reset timer
            setValve(0);
            aboveL1Since = -1;
        }
    }

    // Called by MQTT callback when new level arrives
    public synchronized void onLevelReceived(double level) {
        waterLevel  = level;
        lastMsgTime = System.currentTimeMillis();
        levelHistory[historyIdx] = level;
        historyIdx = (historyIdx + 1) % N;
        if (historyCount < N) historyCount++;

        if (state == SystemState.UNCONNECTED) {
            System.out.println("[CUS] Network restored → AUTOMATIC");
            setState(SystemState.AUTOMATIC);
        }
    }

    // Called by WCS serial when button pressed
    public synchronized void onButtonPress() {
        if (state == SystemState.AUTOMATIC) {
            setState(SystemState.MANUAL);
        } else if (state == SystemState.MANUAL) {
            setState(SystemState.AUTOMATIC);
        }
    }

    // Called by WCS serial when valve report received
    public synchronized void onValveReport(int percent) {
        if (state == SystemState.MANUAL) {
            valvePercent = percent; // in manual, WCS drives the value
        }
    }

    // Called by DBS HTTP (switch mode button)
    public synchronized void onDashboardModeSwitch(String newMode) {
        if ("MANUAL".equalsIgnoreCase(newMode))    setState(SystemState.MANUAL);
        if ("AUTOMATIC".equalsIgnoreCase(newMode)) setState(SystemState.AUTOMATIC);
    }

    // Called by DBS HTTP (valve widget in manual mode)
    public synchronized void onDashboardValveSet(int percent) {
        if (state == SystemState.MANUAL) {
            setValve(percent);
        }
    }

    void setState(SystemState s) {
        state = s;
        System.out.println("[CUS] State → " + s);
    }

    void setValve(int percent) {
        valvePercent = Math.max(0, Math.min(100, percent));
    }

    // ── MQTT ────────────────────────────────────────────────────────────────
    void connectMQTT() {
        try {
            mqttClient = new MqttClient(MQTT_BROKER, MQTT_CLIENT_ID, new MemoryPersistence());
            MqttConnectOptions opts = new MqttConnectOptions();
            opts.setAutomaticReconnect(true);
            opts.setCleanSession(true);
            mqttClient.connect(opts);
            mqttClient.subscribe(MQTT_TOPIC_LEVEL, 1, (topic, msg) -> {
                String payload = new String(msg.getPayload()).trim();
                try {
                    double level = Double.parseDouble(payload);
                    onLevelReceived(level);
                } catch (NumberFormatException e) {
                    System.err.println("[CUS] Bad MQTT payload: " + payload);
                }
            });
            System.out.println("[CUS] MQTT connected to " + MQTT_BROKER);
        } catch (MqttException e) {
            System.err.println("[CUS] MQTT connection failed: " + e.getMessage());
        }
    }

    // ── Snapshot for DBS ─────────────────────────────────────────────────────
    public synchronized double[] getLevelHistory() {
        double[] hist = new double[historyCount];
        for (int i = 0; i < historyCount; i++) {
            int idx = (historyIdx - historyCount + i + N) % N;
            hist[i] = levelHistory[idx];
        }
        return hist;
    }
}
