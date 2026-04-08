using System;
using System.Globalization;
using System.IO.Ports;
using System.Linq;
using System.Text;
using System.Windows;
using System.Windows.Controls;

namespace foc_host
{
    public partial class MainWindow : Window
    {
        private SerialPort _serialPort = new SerialPort();
        private bool _isWaveRunning = false;

        public MainWindow()
        {
            InitializeComponent();

            InitSerialPort();
            BindEvents();
            RefreshPortList();
            UpdatePortState(false);
        }

        #region 初始化

        private void InitSerialPort()
        {
            _serialPort.Encoding = Encoding.ASCII;
            _serialPort.DataReceived += SerialPort_DataReceived;
        }

        private void BindEvents()
        {
            ButtonRefreshPort.Click += ButtonRefreshPort_Click;
            ButtonOpenPort.Click += ButtonOpenPort_Click;
            ButtonClosePort.Click += ButtonClosePort_Click;

            ButtonClearSerialContent.Click += ButtonClearSerialContent_Click;

            ButtonReadParam.Click += ButtonReadParam_Click;
            ButtonWriteParam.Click += ButtonWriteParam_Click;
            ButtonSendSpeedCommand.Click += ButtonSendSpeedCommand_Click;

            ButtonStartWave.Click += ButtonStartWave_Click;
            ButtonClearWave.Click += ButtonClearWave_Click;

            RadioButtonHex.Checked += RadioButtonDisplayMode_Checked;
            RadioButtonAscii.Checked += RadioButtonDisplayMode_Checked;
        }

        #endregion

        #region 串口基础功能

        private void RefreshPortList()
        {
            try
            {
                string currentPort = ComboBoxPort.SelectedItem as string;

                ComboBoxPort.ItemsSource = null;
                string[] ports = SerialPort.GetPortNames()
                                           .OrderBy(p => p)
                                           .ToArray();

                ComboBoxPort.ItemsSource = ports;

                if (ports.Length > 0)
                {
                    if (!string.IsNullOrWhiteSpace(currentPort) && ports.Contains(currentPort))
                    {
                        ComboBoxPort.SelectedItem = currentPort;
                    }
                    else
                    {
                        ComboBoxPort.SelectedIndex = 0;
                    }
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show($"刷新串口失败：{ex.Message}", "错误", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        private void OpenSerialPort()
        {
            if (_serialPort.IsOpen)
            {
                return;
            }

            if (ComboBoxPort.SelectedItem == null)
            {
                MessageBox.Show("请先选择串口号。", "提示", MessageBoxButton.OK, MessageBoxImage.Warning);
                return;
            }

            try
            {
                string portName = ComboBoxPort.SelectedItem.ToString();
                string baudRateText = GetSelectedBaudRateText();

                if (!int.TryParse(baudRateText, out int baudRate))
                {
                    MessageBox.Show("波特率无效。", "提示", MessageBoxButton.OK, MessageBoxImage.Warning);
                    return;
                }

                _serialPort.PortName = portName;
                _serialPort.BaudRate = baudRate;
                _serialPort.DataBits = 8;
                _serialPort.StopBits = StopBits.One;
                _serialPort.Parity = Parity.None;
                _serialPort.ReadTimeout = 500;
                _serialPort.WriteTimeout = 500;

                _serialPort.Open();

                UpdatePortState(true);
                AppendSerialText($"[系统] 串口已打开：{portName} @ {baudRate}\r\n");
            }
            catch (Exception ex)
            {
                MessageBox.Show($"打开串口失败：{ex.Message}", "错误", MessageBoxButton.OK, MessageBoxImage.Error);
                UpdatePortState(false);
            }
        }

        private void CloseSerialPort()
        {
            try
            {
                if (_serialPort != null && _serialPort.IsOpen)
                {
                    _serialPort.Close();
                    AppendSerialText("[系统] 串口已关闭\r\n");
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show($"关闭串口失败：{ex.Message}", "错误", MessageBoxButton.OK, MessageBoxImage.Error);
            }
            finally
            {
                UpdatePortState(false);
            }
        }

        private void UpdatePortState(bool isConnected)
        {
            TextBlockPortState.Text = isConnected ? "状态：已连接" : "状态：未连接";
            TextBlockPortState.Foreground = isConnected
                ? System.Windows.Media.Brushes.SeaGreen
                : System.Windows.Media.Brushes.IndianRed;

            ButtonOpenPort.IsEnabled = !isConnected;
            ButtonClosePort.IsEnabled = isConnected;
            ComboBoxPort.IsEnabled = !isConnected;
            ComboBoxBaudRate.IsEnabled = !isConnected;
        }

        private string GetSelectedBaudRateText()
        {
            if (ComboBoxBaudRate.SelectedItem is ComboBoxItem item)
            {
                return item.Content?.ToString() ?? "115200";
            }

            return "115200";
        }

        #endregion

        #region 串口接收显示

        private void SerialPort_DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            try
            {
                int len = _serialPort.BytesToRead;
                if (len <= 0)
                {
                    return;
                }

                byte[] buffer = new byte[len];
                _serialPort.Read(buffer, 0, len);

                Dispatcher.Invoke(() =>
                {
                    if (RadioButtonHex.IsChecked == true)
                    {
                        string hexText = BitConverter.ToString(buffer).Replace("-", " ");
                        AppendSerialText(hexText + " ");
                    }
                    else
                    {
                        string asciiText = Encoding.ASCII.GetString(buffer);
                        AppendSerialText(asciiText);
                    }

                    // 这里可以扩展做实时波形解析
                    // ParseWaveData(buffer);
                });
            }
            catch (Exception ex)
            {
                Dispatcher.Invoke(() =>
                {
                    AppendSerialText($"\r\n[错误] 串口接收异常：{ex.Message}\r\n");
                });
            }
        }

        private void AppendSerialText(string text)
        {
            TextBoxSerialContent.AppendText(text);
            TextBoxSerialContent.ScrollToEnd();
        }

        #endregion

        #region 发送基础函数

        private bool EnsurePortOpened()
        {
            if (_serialPort == null || !_serialPort.IsOpen)
            {
                MessageBox.Show("串口尚未打开。", "提示", MessageBoxButton.OK, MessageBoxImage.Warning);
                return false;
            }

            return true;
        }

        private void SendBytes(byte[] data)
        {
            if (!EnsurePortOpened())
            {
                return;
            }

            try
            {
                _serialPort.Write(data, 0, data.Length);

                string log = BitConverter.ToString(data).Replace("-", " ");
                AppendSerialText($"\r\n[发送HEX] {log}\r\n");
            }
            catch (Exception ex)
            {
                MessageBox.Show($"发送失败：{ex.Message}", "错误", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        private void SendString(string text)
        {
            if (!EnsurePortOpened())
            {
                return;
            }

            try
            {
                _serialPort.Write(text);
                AppendSerialText($"\r\n[发送ASCII] {text}\r\n");
            }
            catch (Exception ex)
            {
                MessageBox.Show($"发送失败：{ex.Message}", "错误", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        #endregion

        #region 按钮事件

        private void ButtonRefreshPort_Click(object sender, RoutedEventArgs e)
        {
            RefreshPortList();
        }

        private void ButtonOpenPort_Click(object sender, RoutedEventArgs e)
        {
            OpenSerialPort();
        }

        private void ButtonClosePort_Click(object sender, RoutedEventArgs e)
        {
            CloseSerialPort();
        }

        private void ButtonClearSerialContent_Click(object sender, RoutedEventArgs e)
        {
            TextBoxSerialContent.Clear();
        }

        private void RadioButtonDisplayMode_Checked(object sender, RoutedEventArgs e)
        {
            if (RadioButtonHex.IsChecked == true)
            {
                AppendSerialText("\r\n[系统] 当前显示模式：十六进制\r\n");
            }
            else
            {
                AppendSerialText("\r\n[系统] 当前显示模式：ASCII\r\n");
            }
        }

        private void ButtonStartWave_Click(object sender, RoutedEventArgs e)
        {
            _isWaveRunning = !_isWaveRunning;
            ButtonStartWave.Content = _isWaveRunning ? "停止显示" : "开始显示";

            AppendSerialText(_isWaveRunning
                ? "\r\n[系统] 已开始波形显示\r\n"
                : "\r\n[系统] 已停止波形显示\r\n");

            // 这里可以根据协议发送“开始/停止上传波形”的命令
            // byte[] cmd = BuildWaveSwitchCommand(_isWaveRunning);
            // SendBytes(cmd);
        }

        private void ButtonClearWave_Click(object sender, RoutedEventArgs e)
        {
            // 后面如果你接入图表控件，在这里清空曲线数据
            AppendSerialText("\r\n[系统] 已清空波形缓存\r\n");
        }

        private void ButtonReadParam_Click(object sender, RoutedEventArgs e)
        {
            if (!EnsurePortOpened())
            {
                return;
            }

            // 这里发送“读取参数”命令
            // 你后面替换成自己的协议
            // 示例：SendBytes(new byte[] { 0xAA, 0x01, 0x55 });

            AppendSerialText("\r\n[系统] 发送读取参数命令\r\n");
        }

        private void ButtonWriteParam_Click(object sender, RoutedEventArgs e)
        {
            if (!EnsurePortOpened())
            {
                return;
            }

            if (!TryGetPidValues(out double idKp, out double idKi, out double idKd,
                                 out double iqKp, out double iqKi, out double iqKd,
                                 out double speedKp, out double speedKi, out double speedKd))
            {
                return;
            }

            // 这里你需要根据自己的下位机协议封包
            // 比如：
            // byte[] cmd = BuildWritePidCommand(...);
            // SendBytes(cmd);

            string msg =
                $"\r\n[系统] 写入参数：\r\n" +
                $"Id: Kp={idKp}, Ki={idKi}, Kd={idKd}\r\n" +
                $"Iq: Kp={iqKp}, Ki={iqKi}, Kd={iqKd}\r\n" +
                $"Speed: Kp={speedKp}, Ki={speedKi}, Kd={speedKd}\r\n";

            AppendSerialText(msg);
        }

        private void ButtonSendSpeedCommand_Click(object sender, RoutedEventArgs e)
        {
            if (!EnsurePortOpened())
            {
                return;
            }

            if (!double.TryParse(TextBoxSetSpeed.Text.Trim(),
                                 NumberStyles.Float,
                                 CultureInfo.InvariantCulture,
                                 out double speed))
            {
                if (!double.TryParse(TextBoxSetSpeed.Text.Trim(), out speed))
                {
                    MessageBox.Show("速度值格式错误。", "提示", MessageBoxButton.OK, MessageBoxImage.Warning);
                    return;
                }
            }

            // 这里根据你的通信协议封包
            // 例如：
            // byte[] cmd = BuildSetSpeedCommand(speed);
            // SendBytes(cmd);

            AppendSerialText($"\r\n[系统] 发送速度指令：{speed} degree/s\r\n");
        }

        #endregion

        #region PID 参数读取辅助

        private bool TryGetPidValues(out double idKp, out double idKi, out double idKd,
                                     out double iqKp, out double iqKi, out double iqKd,
                                     out double speedKp, out double speedKi, out double speedKd)
        {
            idKp = idKi = idKd = 0;
            iqKp = iqKi = iqKd = 0;
            speedKp = speedKi = speedKd = 0;

            bool ok =
                TryParseTextBox(TextBoxIdKp, "Id.Kp", out idKp) &&
                TryParseTextBox(TextBoxIdKi, "Id.Ki", out idKi) &&
                TryParseTextBox(TextBoxIdKd, "Id.Kd", out idKd) &&
                TryParseTextBox(TextBoxIqKp, "Iq.Kp", out iqKp) &&
                TryParseTextBox(TextBoxIqKi, "Iq.Ki", out iqKi) &&
                TryParseTextBox(TextBoxIqKd, "Iq.Kd", out iqKd) &&
                TryParseTextBox(TextBoxSpeedKp, "Speed.Kp", out speedKp) &&
                TryParseTextBox(TextBoxSpeedKi, "Speed.Ki", out speedKi) &&
                TryParseTextBox(TextBoxSpeedKd, "Speed.Kd", out speedKd);

            return ok;
        }

        private bool TryParseTextBox(TextBox textBox, string fieldName, out double value)
        {
            value = 0;
            string text = textBox.Text.Trim();

            if (double.TryParse(text, NumberStyles.Float, CultureInfo.InvariantCulture, out value))
            {
                return true;
            }

            if (double.TryParse(text, out value))
            {
                return true;
            }

            MessageBox.Show($"{fieldName} 输入格式错误。", "提示", MessageBoxButton.OK, MessageBoxImage.Warning);
            textBox.Focus();
            textBox.SelectAll();
            return false;
        }

        #endregion

        #region 协议封包示例（你后续自己替换）

        /*
        private byte[] BuildSetSpeedCommand(double speed)
        {
            // 这里只是示例
            // 例如把 double 放大 1000 倍转 int，再打包
            int speedInt = (int)(speed * 1000);

            byte[] data = new byte[6];
            data[0] = 0xAA;
            data[1] = 0x10;
            data[2] = (byte)((speedInt >> 8) & 0xFF);
            data[3] = (byte)(speedInt & 0xFF);
            data[4] = CalcChecksum(data, 4);
            data[5] = 0x55;

            return data;
        }

        private byte CalcChecksum(byte[] data, int length)
        {
            byte sum = 0;
            for (int i = 0; i < length; i++)
            {
                sum += data[i];
            }
            return sum;
        }
        */

        #endregion

        #region 窗口关闭处理

        protected override void OnClosed(EventArgs e)
        {
            try
            {
                if (_serialPort != null)
                {
                    if (_serialPort.IsOpen)
                    {
                        _serialPort.Close();
                    }

                    _serialPort.DataReceived -= SerialPort_DataReceived;
                    _serialPort.Dispose();
                }
            }
            catch
            {
            }

            base.OnClosed(e);
        }

        #endregion
    }
}