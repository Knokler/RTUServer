"""Read-only hardware smoke test. Requires pyserial and Mosquitto CLI on Windows.

Opening --serial-port normally resets Arduino. No relay/config write commands are sent.
Disable the old Node-RED MQTT-to-TCP bridge before this test to avoid duplicate replies.
"""
import argparse
import pathlib
import queue
import socket
import subprocess
import threading
import time


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--broker', default='192.168.120.6')
    parser.add_argument('--device-ip', default='192.168.120.104')
    parser.add_argument('--device-id', default='rtu01')
    parser.add_argument('--serial-port')
    parser.add_argument('--mosquitto-dir', default='C:/Program Files/mosquitto')
    args = parser.parse_args()
    prefix = 'powerswitch/' + args.device_id
    stop = threading.Event()
    serial_lines = queue.Queue()
    serial_port = None

    def read_serial():
        while not stop.is_set():
            line = serial_port.readline().decode(errors='replace').replace('\x00', '').strip()
            if line:
                print('SERIAL:', line, flush=True)
                serial_lines.put(line)

    def mqtt(executable, options):
        command = [str(pathlib.Path(args.mosquitto_dir) / executable),
                   '-h', args.broker, '-p', '1883', '-V', 'mqttv311'] + options
        result = subprocess.run(command, capture_output=True, text=True, timeout=8, check=True)
        return result.stdout.strip()

    def tcp(command):
        with socket.create_connection((args.device_ip, 5020), timeout=4) as client:
            client.sendall((command + '\n').encode('ascii'))
            response = bytearray()
            while b'\n' not in response:
                chunk = client.recv(128)
                if not chunk:
                    break
                response.extend(chunk)
            return response.decode('ascii').strip()

    thread = None
    try:
        if args.serial_port:
            import serial
            serial_port = serial.Serial(args.serial_port, 9600, timeout=0.25)
            thread = threading.Thread(target=read_serial, daemon=True)
            thread.start()
            deadline = time.monotonic() + 65
            while time.monotonic() < deadline:
                try:
                    line = serial_lines.get(timeout=1)
                except queue.Empty:
                    continue
                if line == 'MQTT CONNECTED':
                    break
            else:
                raise RuntimeError('No MQTT CONNECTED in serial log within 65 seconds')

        availability = mqtt('mosquitto_sub.exe', ['-t', prefix + '/availability', '-C', '1', '-W', '5'])
        print('AVAILABILITY:', availability, flush=True)
        if availability != 'online':
            raise RuntimeError('Device is not online')
        for command in ['GET STATE', 'PING', 'GET CONFIG']:
            tcp_reply = tcp(command)
            mqtt_reply = mqtt('mosquitto_rr.exe', ['-t', prefix + '/command',
                              '-e', prefix + '/response', '-R', '-m', command])
            print(f'{command}: TCP={tcp_reply!r}; MQTT={mqtt_reply!r}', flush=True)
            if not tcp_reply or mqtt_reply != tcp_reply:
                raise RuntimeError('MQTT and TCP replies differ')
            if command == 'GET STATE' and not tcp_reply.startswith('STATE R1='):
                raise RuntimeError('Invalid STATE reply')
            if command == 'PING' and tcp_reply != 'PONG':
                raise RuntimeError('Invalid PING reply')
            if command == 'GET CONFIG' and not tcp_reply.startswith('CONFIG R1='):
                raise RuntimeError('Invalid CONFIG reply')
        state = mqtt('mosquitto_sub.exe', ['-t', prefix + '/state', '-C', '1', '-W', '5'])
        if state != tcp('GET STATE'):
            raise RuntimeError('Retained state differs from TCP state')
        print('PASS: MQTT/TCP read replies match; retained state and online received.', flush=True)
    finally:
        stop.set()
        if thread:
            thread.join(timeout=1)
        if serial_port:
            serial_port.close()


if __name__ == '__main__':
    main()
