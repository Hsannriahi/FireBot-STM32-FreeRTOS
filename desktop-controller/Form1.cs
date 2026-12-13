using InTheHand.Net.Bluetooth;
using InTheHand.Net.Sockets;
using System;
using System.Diagnostics;
using System.Drawing;
using System.Linq;
using System.Net.Sockets;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace Commande_Robot
{
    public partial class Form1 : Form
    {
        private BluetoothClient bluetoothClient;
        private BluetoothDeviceInfo device;
        private int lastSentValue = -1; // Pour éviter l'envoi répétitif de la même valeur

        public Form1()
        {
            InitializeComponent();
            InitializeBluetooth();

            // Test d'envoi de données direct après la connexion
            //SendData("le Robot est pret a etre commander \r");
        }

        // Initialisation de la connexion Bluetooth
        private void InitializeBluetooth()
        {
            try
            {
                bluetoothClient = new BluetoothClient();

                // Recherche des périphériques Bluetooth et conversion en tableau
                BluetoothDeviceInfo[] devices = bluetoothClient.DiscoverDevices().ToArray();

                // Rechercher et connecter au périphérique cible
                foreach (var dev in devices)
                {
                    if (dev.DeviceName == "HC-05") // Remplacez par le nom de votre périphérique
                    {
                        device = dev;
                        bluetoothClient.Connect(device.DeviceAddress, BluetoothService.SerialPort);
                        MessageBox.Show("Connecté au périphérique Bluetooth : " + device.DeviceName);
                        break;
                    }
                }

                if (device == null)
                {
                    MessageBox.Show("Périphérique Bluetooth non trouvé.");
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Erreur de connexion Bluetooth : " + ex.Message);
            }
        }

        // Méthode pour envoyer des données via Bluetooth
        private void SendData(string data)
        {
            if (device != null && bluetoothClient.Connected)
            {
                try
                {
                    Debug.WriteLine("Tentative d'envoi des données : " + data);
                    byte[] buffer = Encoding.ASCII.GetBytes(data);
                    bluetoothClient.GetStream().Write(buffer, 0, buffer.Length);
                    bluetoothClient.GetStream().Flush(); // Assure l'envoi immédiat des données
                    Debug.WriteLine("Données envoyées avec succès.");
                    MessageBox.Show("Données envoyées : " + data);
                }
                catch (Exception ex)
                {
                    Debug.WriteLine("Erreur d'envoi : " + ex.Message);
                    MessageBox.Show("Erreur d'envoi : " + ex.Message);
                }
            }
            else
            {
                Debug.WriteLine("Périphérique non connecté.");
                MessageBox.Show("Périphérique non connecté.");
            }
        }

        // Événements Click pour chaque bouton
        private void btnAvant_Click(object sender, EventArgs e)
        {
            Debug.WriteLine("Bouton Avant cliqué.");
            SendData("A\r"); // Envoie "A" pour "Avant"
        }

        private void btnArriere_Click(object sender, EventArgs e)
        {
            Debug.WriteLine("Bouton Arrière cliqué.");
            SendData("R\r"); // Envoie "R" pour "Arrière"
        }

        private void btnGauche_Click(object sender, EventArgs e)
        {
            Debug.WriteLine("Bouton Gauche cliqué.");
            SendData("G\r"); // Envoie "G" pour "Gauche"
        }

        private void btnDroite_Click(object sender, EventArgs e)
        {
            Debug.WriteLine("Bouton Droite cliqué.");
            SendData("D\r"); // Envoie "D" pour "Droite"
        }

        private void pictureBox1_Click(object sender, EventArgs e)
        {
            // Si vous souhaitez ajouter une action lorsqu'on clique sur l'image, vous pouvez ici
        }

        private void Form1_Load(object sender, EventArgs e)
        {
            // Configure le label pour afficher l'heure
            lblTime.Text = DateTime.Now.ToString("HH:mm:ss");

            // Démarre le timer
            timer1.Start();

            // Démarre la réception des données Bluetooth
            Task.Run(() => ReceiveBluetoothData());  // Lancer la réception dans un thread séparé
        }

        // Mise à jour de l'heure à chaque tick du timer
        private void timer1_Tick(object sender, EventArgs e)
        {
            lblTime.Text = DateTime.Now.ToString("HH:mm:ss");
        }

        private void textBox1_TextChanged(object sender, EventArgs e)
        {
            // Cette méthode ne fait rien pour l'instant, mais elle peut être utilisée pour des événements de changement
        }

        private void StartReceivingData()
        {
            Thread receiveThread = new Thread(new ThreadStart(ReceiveBluetoothData));
            receiveThread.IsBackground = true;  // Le thread se fermera automatiquement lorsque l'application se termine
            receiveThread.Start();
        }

        private void ReceiveBluetoothData()
        {
            try
            {
                // Vérifier si le client Bluetooth est connecté
                if (bluetoothClient.Connected)
                {
                    UpdateReceivedMessages("Connected to the Bluetooth device!");

                    NetworkStream stream = bluetoothClient.GetStream();

                    // Buffer pour recevoir les données
                    byte[] receiveBuffer = new byte[1024];  // Taille du tampon pour les données reçues
                    StringBuilder receivedData = new StringBuilder();  // Utilisation d'un StringBuilder pour accumuler les données

                    while (bluetoothClient.Connected)
                    {
                        int bytesRead = stream.Read(receiveBuffer, 0, receiveBuffer.Length);  // Lire les données du flux

                        if (bytesRead > 0)
                        {
                            // Convertir les données reçues en chaîne
                            string dataPart = Encoding.UTF8.GetString(receiveBuffer, 0, bytesRead);
                            receivedData.Append(dataPart);  // Ajouter la partie reçue au StringBuilder

                            // Vérifier si le caractère de fin (comme \n ou \r) est trouvé
                            if (dataPart.Contains("\n") || dataPart.Contains("\r"))
                            {
                                // Une chaîne complète a été reçue, on l'affiche
                                UpdateReceivedMessages( receivedData.ToString());

                                // Réinitialiser pour recevoir la prochaine donnée
                                receivedData.Clear();
                            }
                        }
                        else
                        {
                            UpdateReceivedMessages("No data received.");
                        }
                    }
                }
                else
                {
                    UpdateReceivedMessages("Connection failed.");
                }
            }
            catch (Exception ex)
            {
                UpdateReceivedMessages($"Error: {ex.Message}");
            }
        }



        private void UpdateReceivedMessages(string message)
        {
            if (txtMessages.InvokeRequired)
            {
                txtMessages.Invoke(new MethodInvoker(delegate { AppendColoredMessage(message); }));
            }
            else
            {
                AppendColoredMessage(message);
            }
        }

        private void AppendColoredMessage(string message)
        {
            // Nettoyer les caractères parasites
            string cleanedMessage = CleanMessage(message);

            // Ajouter l'heure actuelle au message
            string timestamp = DateTime.Now.ToString("[HH:mm:ss] ");
            string fullMessage = $"{timestamp}{cleanedMessage}";

            // Déterminer la couleur en fonction du type de message
            if (cleanedMessage.StartsWith("Urgent"))
            {
                txtMessages.SelectionColor = Color.Red; // Rouge pour les messages urgents
            }
            else if (cleanedMessage.StartsWith("Notification"))
            {
                txtMessages.SelectionColor = Color.Blue; // Bleu pour les notifications
            }
            else
            {
                txtMessages.SelectionColor = Color.Black; // Noir pour les autres messages
            }

            // Ajouter le message suivi d'un saut de ligne
            txtMessages.AppendText(fullMessage + Environment.NewLine);

            // Réinitialiser la couleur pour le texte suivant
            txtMessages.SelectionColor = txtMessages.ForeColor;
        }

        private string CleanMessage(string message)
        {
            // Supprime les caractères non affichables ou parasites
            return new string(message.Where(c => !char.IsControl(c) || c == '\r' || c == '\n').ToArray()).Trim();
        }
        private void btnClear_Click(object sender, EventArgs e)
        {
            txtMessages.Clear();
        }

        private void groupBox1_Enter(object sender, EventArgs e)
        {

        }

        private void label1_Click(object sender, EventArgs e)
        {

        }

        private void pompe_Click(object sender, EventArgs e)
        {
            Debug.WriteLine("Bouton Pompe cliqué.");
            SendData("P\r"); // Toggle the pump relay
        }
    }
}
