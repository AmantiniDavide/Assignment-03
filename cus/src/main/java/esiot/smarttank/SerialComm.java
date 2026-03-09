package esiot.smarttank;

import com.fazecast.jSerialComm.SerialPort;

/**
 * SerialComm - manages serial communication with WCS.
 *
 * Protocol:
 *   CUS → WCS:  "VS:<0-100>\n"   set valve percent
 *               "MS:AUTO\n" | "MS:MANUAL\n" | "MS:UNCONNECTED\n"
 *   WCS → CUS:  "VR:<0-100>\n"   valve report
 *               "MR:AUTO\n" | "MR:MANUAL\n" | "MR:UNCONNECTED\n"
 *               "BP\n"           button press
 */
public class SerialComm extends Thread {

    private static final String BAUD       = "9600";
    private static final String PORT_NAME  = "/dev/ttyUSB0"; // ← change to your port

    private final CUS cus;
    private SerialPort port;
    private StringBuilder buffer = new StringBuilder();

    public SerialComm(CUS cus) {
        this.cus = cus;
        setDaemon(true);
    }

    @Override
    public void run() {
        port = openPort();
        if (port == null) {
            System.err.println("[Serial] Could not open port " + PORT_NAME);
            return;
        }
        System.out.println("[Serial] Connected on " + PORT_NAME);

        byte[] readBuf = new byte[256];
        while (!Thread.interrupted()) {
            int n = port.readBytes(readBuf, readBuf.length);
            if (n > 0) {
                String chunk = new String(readBuf, 0, n);
                buffer.append(chunk);
                processBuffer();
            }
            try { Thread.sleep(10); } catch (InterruptedException e) { break; }
        }
    }

    private SerialPort openPort() {
        SerialPort[] ports = SerialPort.getCommPorts();
        for (SerialPort p : ports) {
            System.out.println("[Serial] Found port: " + p.getSystemPortName());
        }
        SerialPort p = SerialPort.getCommPort(PORT_NAME);
        p.setBaudRate(Integer.parseInt(BAUD));
        p.setNumDataBits(8);
        p.setNumStopBits(SerialPort.ONE_STOP_BIT);
        p.setParity(SerialPort.NO_PARITY);
        p.setComPortTimeouts(SerialPort.TIMEOUT_READ_SEMI_BLOCKING, 100, 0);
        if (p.openPort()) return p;
        return null;
    }

    private void processBuffer() {
        int idx;
        while ((idx = buffer.indexOf("\n")) >= 0) {
            String line = buffer.substring(0, idx).trim();
            buffer.delete(0, idx + 1);
            if (!line.isEmpty()) handleMessage(line);
        }
    }

    private void handleMessage(String msg) {
        System.out.println("[Serial] ← " + msg);
        if (msg.startsWith("VR:")) {
            try {
                int val = Integer.parseInt(msg.substring(3).trim());
                cus.onValveReport(val);
            } catch (NumberFormatException ignored) {}
        } else if (msg.startsWith("MR:")) {
            // mode report from WCS – informational, CUS is authoritative
        } else if (msg.equals("BP")) {
            cus.onButtonPress();
        }
    }

    public void sendValveCommand(int percent) {
        sendLine("VS:" + percent);
    }

    public void sendModeCommand(String mode) {
        sendLine("MS:" + mode);
    }

    private void sendLine(String msg) {
        if (port == null || !port.isOpen()) return;
        byte[] data = (msg + "\n").getBytes();
        port.writeBytes(data, data.length);
    }
}
