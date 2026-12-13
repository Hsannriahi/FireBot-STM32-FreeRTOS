namespace Commande_Robot
{
    partial class Form1
    {
        private System.ComponentModel.IContainer components = null;

        private System.Windows.Forms.Button btnAvant;
        private System.Windows.Forms.Button btnArriere;
        private System.Windows.Forms.Button btnGauche;
        private System.Windows.Forms.Button btnDroite;
        private System.Windows.Forms.Label lblTime;
        private System.Windows.Forms.Timer timer1;
        private System.Windows.Forms.PictureBox pictureBox1;

        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        private void InitializeComponent()
        {
            this.components = new System.ComponentModel.Container();
            this.btnAvant = new System.Windows.Forms.Button();
            this.btnArriere = new System.Windows.Forms.Button();
            this.btnGauche = new System.Windows.Forms.Button();
            this.btnDroite = new System.Windows.Forms.Button();
            this.lblTime = new System.Windows.Forms.Label();
            this.timer1 = new System.Windows.Forms.Timer(this.components);
            this.pictureBox1 = new System.Windows.Forms.PictureBox();
            this.txtMessages = new System.Windows.Forms.RichTextBox();
            this.btnClear = new System.Windows.Forms.Button();
            this.label1 = new System.Windows.Forms.Label();
            this.pompe = new System.Windows.Forms.Button();
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox1)).BeginInit();
            this.SuspendLayout();
            // 
            // btnAvant
            // 
            this.btnAvant.BackColor = System.Drawing.Color.Blue;
            this.btnAvant.ForeColor = System.Drawing.Color.White;
            this.btnAvant.Location = new System.Drawing.Point(196, 110);
            this.btnAvant.Name = "btnAvant";
            this.btnAvant.Size = new System.Drawing.Size(75, 23);
            this.btnAvant.TabIndex = 6;
            this.btnAvant.Text = "Avant";
            this.btnAvant.UseVisualStyleBackColor = false;
            this.btnAvant.Click += new System.EventHandler(this.btnAvant_Click);
            // 
            // btnArriere
            // 
            this.btnArriere.BackColor = System.Drawing.Color.Blue;
            this.btnArriere.ForeColor = System.Drawing.Color.White;
            this.btnArriere.Location = new System.Drawing.Point(196, 233);
            this.btnArriere.Name = "btnArriere";
            this.btnArriere.Size = new System.Drawing.Size(75, 23);
            this.btnArriere.TabIndex = 5;
            this.btnArriere.Text = "Arrière";
            this.btnArriere.UseVisualStyleBackColor = false;
            this.btnArriere.Click += new System.EventHandler(this.btnArriere_Click);
            // 
            // btnGauche
            // 
            this.btnGauche.BackColor = System.Drawing.Color.Yellow;
            this.btnGauche.ForeColor = System.Drawing.Color.Black;
            this.btnGauche.Location = new System.Drawing.Point(107, 181);
            this.btnGauche.Name = "btnGauche";
            this.btnGauche.Size = new System.Drawing.Size(75, 23);
            this.btnGauche.TabIndex = 4;
            this.btnGauche.Text = "Gauche";
            this.btnGauche.UseVisualStyleBackColor = false;
            this.btnGauche.Click += new System.EventHandler(this.btnGauche_Click);
            // 
            // btnDroite
            // 
            this.btnDroite.BackColor = System.Drawing.Color.Yellow;
            this.btnDroite.Location = new System.Drawing.Point(289, 181);
            this.btnDroite.Name = "btnDroite";
            this.btnDroite.Size = new System.Drawing.Size(75, 23);
            this.btnDroite.TabIndex = 3;
            this.btnDroite.Text = "Droite";
            this.btnDroite.UseVisualStyleBackColor = false;
            this.btnDroite.Click += new System.EventHandler(this.btnDroite_Click);
            // 
            // lblTime
            // 
            this.lblTime.AutoSize = true;
            this.lblTime.Location = new System.Drawing.Point(487, 32);
            this.lblTime.Name = "lblTime";
            this.lblTime.Size = new System.Drawing.Size(41, 16);
            this.lblTime.TabIndex = 2;
            this.lblTime.Text = "Label";
            // 
            // timer1
            // 
            this.timer1.Interval = 1000;
            this.timer1.Tick += new System.EventHandler(this.timer1_Tick);
            // 
            // pictureBox1
            // 
            this.pictureBox1.Image = global::Commande_Robot.Properties.Resources.LOGO_ENIT_300_removebg_preview;
            this.pictureBox1.Location = new System.Drawing.Point(12, 7);
            this.pictureBox1.Name = "pictureBox1";
            this.pictureBox1.Size = new System.Drawing.Size(100, 100);
            this.pictureBox1.SizeMode = System.Windows.Forms.PictureBoxSizeMode.StretchImage;
            this.pictureBox1.TabIndex = 1;
            this.pictureBox1.TabStop = false;
            // 
            // txtMessages
            // 
            this.txtMessages.Location = new System.Drawing.Point(12, 295);
            this.txtMessages.Name = "txtMessages";
            this.txtMessages.ReadOnly = true;
            this.txtMessages.Size = new System.Drawing.Size(435, 96);
            this.txtMessages.TabIndex = 7;
            this.txtMessages.Text = "";
            // 
            // btnClear
            // 
            this.btnClear.Location = new System.Drawing.Point(372, 397);
            this.btnClear.Name = "btnClear";
            this.btnClear.Size = new System.Drawing.Size(75, 23);
            this.btnClear.TabIndex = 8;
            this.btnClear.Text = "clear";
            this.btnClear.UseVisualStyleBackColor = true;
            this.btnClear.Click += new System.EventHandler(this.btnClear_Click);
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.ForeColor = System.Drawing.Color.Blue;
            this.label1.Location = new System.Drawing.Point(193, 32);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(171, 16);
            this.label1.TabIndex = 9;
            this.label1.Text = "Interface Commande Robot";
            this.label1.Click += new System.EventHandler(this.label1_Click);
            // 
            // pompe
            // 
            this.pompe.BackColor = System.Drawing.Color.Red;
            this.pompe.Location = new System.Drawing.Point(490, 244);
            this.pompe.Name = "pompe";
            this.pompe.Size = new System.Drawing.Size(75, 23);
            this.pompe.TabIndex = 10;
            this.pompe.Text = "Pompe";
            this.pompe.UseVisualStyleBackColor = false;
            this.pompe.Click += new System.EventHandler(this.pompe_Click);
            // 
            // Form1
            // 
            this.ClientSize = new System.Drawing.Size(617, 450);
            this.Controls.Add(this.pompe);
            this.Controls.Add(this.label1);
            this.Controls.Add(this.btnClear);
            this.Controls.Add(this.txtMessages);
            this.Controls.Add(this.pictureBox1);
            this.Controls.Add(this.lblTime);
            this.Controls.Add(this.btnDroite);
            this.Controls.Add(this.btnGauche);
            this.Controls.Add(this.btnArriere);
            this.Controls.Add(this.btnAvant);
            this.ForeColor = System.Drawing.Color.Black;
            this.Name = "Form1";
            this.Text = "Bluetooth Test";
            this.Load += new System.EventHandler(this.Form1_Load);
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox1)).EndInit();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        private System.Windows.Forms.RichTextBox txtMessages;
        private System.Windows.Forms.Button btnClear;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.Button pompe;
    }
}
