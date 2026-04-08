import serial
import struct
import time
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from collections import deque

# =========================
# 配置区
# =========================
PORT = 'COM7'
BAUDRATE = 115200
DATA_BYTES = 200

IQ_MAX = 10.0
ID_MAX = 10.0

DISPLAY_POINTS = 2000
DT_DISPLAY_POINTS = 500

DECODE_IQ_ID_TO_PHYSICAL = True
SPEED_DIRECT_INT = True


# =========================
# 串口帧解析器
# =========================
class PacketParser:
    def __init__(self, data_bytes):
        self.data_bytes = data_bytes
        self.frame_len = 2 + (1 + data_bytes) * 3
        self.buf = bytearray()

    def feed(self, data: bytes):
        self.buf.extend(data)
        frames = []

        while True:
            header_pos = self.buf.find(b'\xAA\x55')
            if header_pos < 0:
                if len(self.buf) > 4096:
                    self.buf.clear()
                break

            if header_pos > 0:
                del self.buf[:header_pos]

            if len(self.buf) < self.frame_len:
                break

            frame = self.buf[:self.frame_len]

            q_tag_pos = 2
            d_tag_pos = 3 + self.data_bytes
            s_tag_pos = 4 + self.data_bytes * 2

            if (
                frame[q_tag_pos] == ord('Q') and
                frame[d_tag_pos] == ord('D') and
                frame[s_tag_pos] == ord('S')
            ):
                frames.append(bytes(frame))
                del self.buf[:self.frame_len]
            else:
                del self.buf[0]

        return frames


def unpack_int16_array_le(raw: bytes):
    count = len(raw) // 2
    return list(struct.unpack('<' + 'h' * count, raw))


def s16_to_float(values, max_abs):
    return [v / 32767.0 * max_abs for v in values]


def parse_frame(frame: bytes, data_bytes: int):
    idx = 2

    if frame[idx] != ord('Q'):
        raise ValueError('Q tag error')
    idx += 1
    iq_raw = frame[idx:idx + data_bytes]
    idx += data_bytes

    if frame[idx] != ord('D'):
        raise ValueError('D tag error')
    idx += 1
    id_raw = frame[idx:idx + data_bytes]
    idx += data_bytes

    if frame[idx] != ord('S'):
        raise ValueError('S tag error')
    idx += 1
    speed_raw = frame[idx:idx + data_bytes]

    iq = unpack_int16_array_le(iq_raw)
    id_ = unpack_int16_array_le(id_raw)
    speed = unpack_int16_array_le(speed_raw)

    return iq, id_, speed


# =========================
# 主程序
# =========================
def main():
    try:
        ser = serial.Serial(PORT, BAUDRATE, timeout=0.02)
    except Exception as e:
        print(f'串口打开失败: {e}')
        return

    parser = PacketParser(DATA_BYTES)

    iq_hist = deque(maxlen=DISPLAY_POINTS)
    id_hist = deque(maxlen=DISPLAY_POINTS)
    spd_hist = deque(maxlen=DISPLAY_POINTS)
    dt_hist_ms = deque(maxlen=DT_DISPLAY_POINTS)

    fig, (ax1, ax2, ax3, ax4) = plt.subplots(4, 1, figsize=(10, 8), sharex=False)
    fig.canvas.manager.set_window_title('UART Waveform')

    try:
        fig.canvas.manager.window.wm_geometry("1000x800+100+80")
    except Exception:
        pass

    line_iq, = ax1.plot([], [], label='Iq')
    line_id, = ax2.plot([], [], label='Id')
    line_spd, = ax3.plot([], [], label='Speed')
    line_dt, = ax4.plot([], [], label='Frame Interval (ms)')

    ax1.set_title('Iq')
    ax1.set_ylabel('Value')
    ax1.grid(True)
    ax1.legend()

    ax2.set_title('Id')
    ax2.set_ylabel('Value')
    ax2.grid(True)
    ax2.legend()

    ax3.set_title('Speed')
    ax3.set_ylabel('Value')
    ax3.grid(True)
    ax3.legend()

    ax4.set_title('Frame Interval')
    ax4.set_xlabel('Frame Index')
    ax4.set_ylabel('ms')
    ax4.grid(True)
    ax4.legend()

    last_frame_time = None
    running = True

    def on_key(event):
        nonlocal running
        if event.key == 'escape':
            running = False
            plt.close(fig)

    fig.canvas.mpl_connect('key_press_event', on_key)

    def update(_):
        nonlocal last_frame_time, running

        if not running:
            return line_iq, line_id, line_spd, line_dt

        data = ser.read(4096)
        if data:
            frames = parser.feed(data)

            for frame in frames:
                try:
                    now = time.perf_counter()
                    if last_frame_time is not None:
                        dt_ms = (now - last_frame_time) * 1000.0
                        dt_hist_ms.append(dt_ms)
                    last_frame_time = now

                    iq, id_, speed = parse_frame(frame, DATA_BYTES)

                    if DECODE_IQ_ID_TO_PHYSICAL:
                        iq = s16_to_float(iq, IQ_MAX)
                        id_ = s16_to_float(id_, ID_MAX)

                    if SPEED_DIRECT_INT:
                        speed = [float(v) for v in speed]

                    iq_hist.extend(iq)
                    id_hist.extend(id_)
                    spd_hist.extend(speed)

                except Exception as e:
                    print('frame parse error:', e)

        if len(iq_hist) > 0:
            x = list(range(len(iq_hist)))
            line_iq.set_data(x, list(iq_hist))
            ax1.relim()
            ax1.autoscale_view()

        if len(id_hist) > 0:
            x = list(range(len(id_hist)))
            line_id.set_data(x, list(id_hist))
            ax2.relim()
            ax2.autoscale_view()

        if len(spd_hist) > 0:
            x = list(range(len(spd_hist)))
            line_spd.set_data(x, list(spd_hist))
            ax3.relim()
            ax3.autoscale_view()

        if len(dt_hist_ms) > 0:
            x_dt = list(range(len(dt_hist_ms)))
            line_dt.set_data(x_dt, list(dt_hist_ms))
            ax4.relim()
            ax4.autoscale_view()

        return line_iq, line_id, line_spd, line_dt

    ani = FuncAnimation(fig, update, interval=80, blit=False, cache_frame_data=False)
    plt.tight_layout()
    plt.show()

    try:
        ser.close()
    except Exception:
        pass


if __name__ == '__main__':
    main()