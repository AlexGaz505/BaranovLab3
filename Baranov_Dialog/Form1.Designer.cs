namespace Baranov_Dialog
{
    partial class Form1
    {
        private System.ComponentModel.IContainer components = null;

        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        private void InitializeComponent()
        {
            StartButton = new Button();
            StopButton = new Button();
            numberThreads = new NumericUpDown();
            label1 = new Label();
            textMessage = new TextBox();
            SendButton = new Button();
            comboRecipient = new ComboBox();
            label2 = new Label();
            ((System.ComponentModel.ISupportInitialize)numberThreads).BeginInit();
            SuspendLayout();
            // 
            // StartButton
            // 
            StartButton.Location = new Point(266, 168);
            StartButton.Margin = new Padding(4, 5, 4, 5);
            StartButton.Name = "StartButton";
            StartButton.Size = new Size(243, 73);
            StartButton.TabIndex = 0;
            StartButton.Text = "Start";
            StartButton.UseVisualStyleBackColor = true;
            StartButton.Click += StartButton_Click;
            // 
            // StopButton
            // 
            StopButton.Location = new Point(519, 168);
            StopButton.Margin = new Padding(4, 5, 4, 5);
            StopButton.Name = "StopButton";
            StopButton.Size = new Size(224, 73);
            StopButton.TabIndex = 1;
            StopButton.Text = "Stop";
            StopButton.UseVisualStyleBackColor = true;
            StopButton.Click += StopButton_Click;
            // 
            // numberThreads
            // 
            numberThreads.Location = new Point(600, 132);
            numberThreads.Margin = new Padding(4, 5, 4, 5);
            numberThreads.Maximum = new decimal(new int[] { 10000000, 0, 0, 0 });
            numberThreads.Minimum = new decimal(new int[] { 1, 0, 0, 0 });
            numberThreads.Name = "numberThreads";
            numberThreads.Size = new Size(143, 31);
            numberThreads.TabIndex = 2;
            numberThreads.Value = new decimal(new int[] { 1, 0, 0, 0 });
            // 
            // label1
            // 
            label1.AutoSize = true;
            label1.Font = new Font("Segoe UI", 12F);
            label1.Location = new Point(266, 128);
            label1.Margin = new Padding(4, 0, 4, 0);
            label1.Name = "label1";
            label1.Size = new Size(323, 32);
            label1.TabIndex = 4;
            label1.Text = "Количество новых потоков:";
            // 
            // textMessage
            // 
            textMessage.Location = new Point(266, 272);
            textMessage.Margin = new Padding(4, 5, 4, 5);
            textMessage.Multiline = true;
            textMessage.Name = "textMessage";
            textMessage.PlaceholderText = "Введите сообщение...";
            textMessage.Size = new Size(474, 91);
            textMessage.TabIndex = 5;
            // 
            // SendButton
            // 
            SendButton.Location = new Point(266, 392);
            SendButton.Margin = new Padding(4, 5, 4, 5);
            SendButton.Name = "SendButton";
            SendButton.Size = new Size(243, 83);
            SendButton.TabIndex = 6;
            SendButton.Text = "Send";
            SendButton.UseVisualStyleBackColor = true;
            SendButton.Click += SendButton_Click;
            // 
            // comboRecipient
            // 
            comboRecipient.DropDownStyle = ComboBoxStyle.DropDownList;
            comboRecipient.FormattingEnabled = true;
            comboRecipient.Location = new Point(572, 442);
            comboRecipient.Margin = new Padding(4, 5, 4, 5);
            comboRecipient.Name = "comboRecipient";
            comboRecipient.Size = new Size(171, 33);
            comboRecipient.TabIndex = 7;
            // 
            // label2
            // 
            label2.AutoSize = true;
            label2.Font = new Font("Segoe UI", 12F);
            label2.Location = new Point(572, 392);
            label2.Margin = new Padding(4, 0, 4, 0);
            label2.Name = "label2";
            label2.Size = new Size(149, 32);
            label2.TabIndex = 8;
            label2.Text = "Получатель:";
            // 
            // Form1
            // 
            AutoScaleDimensions = new SizeF(10F, 25F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(1121, 694);
            Controls.Add(label2);
            Controls.Add(comboRecipient);
            Controls.Add(SendButton);
            Controls.Add(textMessage);
            Controls.Add(label1);
            Controls.Add(numberThreads);
            Controls.Add(StopButton);
            Controls.Add(StartButton);
            Margin = new Padding(4, 5, 4, 5);
            Name = "Form1";
            Text = "Баранов АС-23-04";
            FormClosing += Form1_FormClosing;
            ((System.ComponentModel.ISupportInitialize)numberThreads).EndInit();
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion

        private Button StartButton;
        private Button StopButton;
        private NumericUpDown numberThreads;
        private Label label1;
        private TextBox textMessage;
        private Button SendButton;
        private ComboBox comboRecipient;
        private Label label2;
    }
}