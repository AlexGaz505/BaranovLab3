using System;
using System.Runtime.InteropServices;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace Baranov_Dialog
{
    public partial class Form1 : Form
    {
        [DllImport("Baranov_DLLTCP.dll", CallingConvention = CallingConvention.Cdecl, CharSet = CharSet.Unicode)]
        public static extern void SendNetworkMessage(int target, int command, string text);

        [DllImport("Baranov_DLLTCP.dll", CallingConvention = CallingConvention.Cdecl)]
        public static extern int ReceiveSyncInfo();

        private int currentThreadCount = -1;
        private System.Windows.Forms.Timer syncTimer;
        private static readonly object networkLock = new object();
        private bool isSyncing = false;

        public Form1()
        {
            InitializeComponent();

            syncTimer = new System.Windows.Forms.Timer();
            syncTimer.Interval = 500;
            syncTimer.Tick += SyncTimer_Tick;
            syncTimer.Start();
        }

        private async void SyncTimer_Tick(object sender, EventArgs e)
        {
            if (isSyncing) return;
            isSyncing = true;

            int count = await Task.Run(() =>
            {
                lock (networkLock)
                {
                    SendNetworkMessage(-2, 2, "");
                    return ReceiveSyncInfo();
                }
            });

            if (count < 0)
            {
                if (currentThreadCount != -1)
                {
                    currentThreadCount = -1;
                    comboRecipient.Items.Clear();
                }
            }
            else
            {
                RefreshComboBox(count);
            }

            isSyncing = false;
        }

        private void RefreshComboBox(int threadCount)
        {
            if (threadCount < 0 || threadCount == currentThreadCount) return;

            currentThreadCount = threadCount;
            int selected = comboRecipient.SelectedIndex;

            comboRecipient.Items.Clear();
            comboRecipient.Items.Add("Главный поток");
            comboRecipient.Items.Add("Все потоки");

            for (int i = 0; i < threadCount; i++)
                comboRecipient.Items.Add($"Поток {i}");

            if (selected >= 0 && selected < comboRecipient.Items.Count)
                comboRecipient.SelectedIndex = selected;
            else if (comboRecipient.Items.Count > 0)
                comboRecipient.SelectedIndex = 0;
        }

        private async Task<bool> ExecuteNetworkCommand(int target, int cmd, string text = "")
        {
            int count = await Task.Run(() =>
            {
                lock (networkLock)
                {
                    SendNetworkMessage(target, cmd, text);
                    return ReceiveSyncInfo();
                }
            });

            if (count < 0)
            {
                MessageBox.Show("Действие невозможно: консоль не запущена или связь потеряна!", "Внимание", MessageBoxButtons.OK, MessageBoxIcon.Warning);
                return false;
            }

            RefreshComboBox(count);
            return true;
        }

        private async void StartButton_Click(object sender, EventArgs e)
        {
            int count = (int)numberThreads.Value;
            for (int i = 0; i < count; i++)
            {
                await ExecuteNetworkCommand(-2, 0);
            }
        }

        private async void StopButton_Click(object sender, EventArgs e)
        {
            await ExecuteNetworkCommand(-2, 1);
        }

        private async void SendButton_Click(object sender, EventArgs e)
        {
            int targetIndex = comboRecipient.SelectedIndex - 2;
            await ExecuteNetworkCommand(targetIndex, 3, textMessage.Text);
        }

        private void comboRecipient_DropDown(object sender, EventArgs e)
        {
        }

        private void Form1_Activated(object sender, EventArgs e)
        {
        }

        private void Form1_FormClosing(object sender, FormClosingEventArgs e)
        {
            syncTimer?.Stop();
            lock (networkLock)
            {
                SendNetworkMessage(-2, 2, "");
                ReceiveSyncInfo();
            }
        }
    }
}