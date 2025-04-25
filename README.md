# 🤖 Motoman GP7 - ROBOMIMIC - Celda Robótica

Bienvenido al proyecto **ROBOMIMIC**: una celda robótica demostrativa con el **robot Motoman GP7**, desarrollada con **ROS Noetic** y **MoveIt**. Diseñado para demostraciones en ferias, este entorno está preparado para ejecutarse de forma distribuida en dispositivos **Jetson**.

---

## 🧰 Requisitos del Sistema

### 💻 Software necesario

- **Ubuntu 20.04 (Focal Fossa)**
- **ROS Noetic** correctamente instalado
- **MoveIt para ROS Noetic**
- **Paquetes industriales Motoman**

### 📦 Instalación de Dependencias

Ejecuta los siguientes comandos:

```bash
source /opt/ros/noetic/setup.bash
sudo rosdep init
rosdep update --as-root apt:false

sudo apt install -y \
    python3-rosinstall \
    python3-rosinstall-generator \
    python3-wstool \
    build-essential \
    python3-vcstool \
    python3-catkin-tools \
    python3-osrf-pycommon \
    ros-noetic-moveit \
    ros-noetic-industrial-core
```

---

## 📂 Instalación del Repositorio

1. Ve al workspace de ROS:
```bash
cd ~/ws_acroba/src
```

2. Clona el repositorio:
```bash
git clone git@github.com:AITIIP/robomimic.git
```

3. Inicializa los submódulos:
```bash
git submodule update --init --recursive
```

4. Para asegurarnos de que el equipo cuente con todos los paquetes necesarios es necesario instalar lo siguiente:
```bash
echo "\033[38;5;2m Instalaciones básicas \033[0m"
sudo apt update
sudp apt -y upgrade
sudo apt install -yq pip tar curl
sudo pip install -U rosdep

echo "\033[38;5;2m Instalación librerias ros-noetic \033[0m"
sudo apt update & upgrade
sudo apt install ros-noetic-cv-bridge
sudo apt install ros-noetic-image-geometry
sudo apt install ros-noetic-moveit-ros-perception
sudo apt install ros-noetic-dnb-msgs

echo "\033[38;5;2m Instalación pypylon \033[0m"
cd ~/ws_acroba/src/robomimic/external/pypylon/ && \
sudo cp -r pylon_aarch64/ /opt/ && \
sudo mv /opt/pylon_aarch64 /opt/pylon && \
sudo chmod 755 /opt/pylon

echo "\033[38;5;2m Librerías python \033[0m"
sudo pip install pip --upgrade
pip3 install opencv-contrib-python==4.8.1.78 opencv-python==4.8.1.78 
pip3 install scipy==1.10.1 numpy==1.23.1 pyquaternion pyyaml rospkg rdp==0.8 onnx 
pip3 install open3d==0.16.0 openpyxl matplotlib==3.2.2
pip3 install pypylon

# echo "\033[38;5;2m Instalando dependencias \033[0m"
# source /opt/ros/noetic/setup.bash
# cd ~/ws_acroba/
# sudo rosdep init
# rosdep update --as-root apt:false
# sudo apt-get install -yq python3-rosinstall python3-rosinstall-generator python3-wstool build-essential python3-vcstool
# sudo apt-get install -yq python3-catkin-tools python3-osrf-pycommon python3-virtualenv
# sudo apt-get install -yq python3-pcl pcl-tools
# sudo apt-get install -yq python3-rosdep
# sudo apt-get install -yq python-is-python3
# sudo apt-get install -yq opencv-licenses
# sudo /bin/bash -c "echo 'export HOME=/home/dummytool' >> /root/.bashrc && source /root/.bashrc"
# export PATH=$PATH:/home/dummytool/.local/bin
# sudo /bin/bash -c "echo 'source /opt/ros/noetic/setup.bash' >> /root/.bashrc"
# sudo sh -c 'echo "yaml https://raw.githubusercontent.com/basler/pylon-ros-camera/master/pylon_camera/rosdep/pylon_sdk.yaml" > /etc/ros/rosdep/sources.list.d/30-pylon_camera.list'
# sudo apt-get install -yq libgl1-mesa-dri libgl1-mesa-glx libxcb-xinerama0 libxcb-xinput0
```

5. Compila el proyecto:
```bash
cd ~/ws_acroba/
catkin build
```

---

# 🚀 Configuración de Servicios en Jetsons

Las celdas se dividen en roles:
- **CORE** (Control del core del sistema debe ser levantado previamente)
- **UI** (UI del sistema)
- **CAMERA** (Captura de imagen y traqueo de bifrustrum)

## 📜 Jetson CORE

### 1. Crear servicio systemd

```bash
sudo nano /etc/systemd/system/robomimic_core.service
```

Contenido:
```ini
[Unit]
Description=Demo robot Service
After=network-online.target
Wants=network-online.target

[Service]
ExecStart=/usr/local/bin/robomimic_startup.sh
Restart=on-failure
User=dummytool
Environment="DISPLAY=:0"
WorkingDirectory=/home/dummytool/ws_acroba

[Install]
WantedBy=multi-user.target
```

### 2. Crear script de inicio

```bash
sudo nano /usr/local/bin/robomimic_startup.sh
```

Contenido:

```bash
#!/bin/bash

# Colores
RED="\033[0;31m"
GREEN="\033[0;32m"
YELLOW="\033[0;33m"
BLUE="\033[0;34m"
NC="\033[0m" # Sin color

echo -e "${GREEN}[INFO] Cargando configuraciones de ROS...${NC}"
source /opt/ros/noetic/setup.bash
source /home/dummytool/ws_acroba/devel/setup.bash
# (cambiar la variable "X" por la IP)
export ROS_MASTER_URI=http://192.168.51.X:11311
export ROS_IP=192.168.51.X
export ROS_HOSTNAME=192.168.51.X

echo -e "${BLUE}[INFO] Lanzando core...${NC}"
roscore
```

Hazlo ejecutable:
```bash
sudo chmod +x /usr/local/bin/robomimic_startup.sh
```

### 3. Habilitar servicio
```bash
sudo systemctl daemon-reload
sudo systemctl enable robomimic_core.service
sudo systemctl start robomimic_core.service
```

### **4. Verificar el Estado del Servicio**

```sh
systemctl status robomimic_core.service
journalctl -u robomimic_core.service --follow
```

---

## 🎯 Jetson UI

### 1. Crear servicio systemd

```bash
sudo nano /etc/systemd/system/robomimic_ui.service
```

Contenido:
```ini
[Unit]
Description=Demo robot Service
After=network-online.target
Wants=network-online.target

[Service]
ExecStart=/usr/local/bin/robomimic_startup.sh
Restart=on-failure
User=dummytool
Environment="DISPLAY=:0"
WorkingDirectory=/home/dummytool/ws_acroba

[Install]
WantedBy=multi-user.target
```

### 2. Crear script de inicio

```bash
sudo nano /usr/local/bin/robomimic_startup.sh
```

Contenido:

```bash
#!/bin/bash

# Colores
RED="\033[0;31m"
GREEN="\033[0;32m"
YELLOW="\033[0;33m"
BLUE="\033[0;34m"
NC="\033[0m" # Sin color

echo -e "${GREEN}[INFO] Cargando configuraciones de ROS...${NC}"
source /opt/ros/noetic/setup.bash
source /home/dummytool/ws_acroba/devel/setup.bash
# (cambiar la variable "X" por la IP)
export ROS_MASTER_URI=http://192.168.51.X:11311
export ROS_IP=192.168.51.X
export ROS_HOSTNAME=192.168.51.X

echo -e "${YELLOW}[INFO] Esperando a que roscore esté listo en ${ROS_MASTER_URI}...${NC}"
while true; do
  # Intenta obtener la lista de topics. Si roscore no está listo, fallará.
  if rostopic list > /dev/null 2>&1; then
    echo -e "${GREEN}[INFO] roscore está listo. Continuando con el lanzamiento de robomimic.launch...${NC}"
    break
  else
    echo -e "${YELLOW}[INFO] roscore no está listo. Reintentando en 5 segundos...${NC}"
    sleep 5
  fi
done

echo -e "${YELLOW}[INFO] Purgando logs...${NC}"
cd ~/ws_acroba
rosclean purge -y

echo -e "${BLUE}[INFO] Lanzando UI...${NC}"
roslaunch camera_custom_panel start.launch
```

Hazlo ejecutable:
```bash
sudo chmod +x /usr/local/bin/robomimic_startup.sh
```

### 3. Habilitar servicio
```bash
sudo systemctl daemon-reload
sudo systemctl enable robomimic_ui.service
sudo systemctl start robomimic_ui.service
```

### **4. Verificar el Estado del Servicio**

```sh
systemctl status robomimic_ui.service
journalctl -u robomimic_ui.service --follow
```

---

## 📸 Jetson CAMERA

### 1. Crear servicio de camara

```bash
sudo nano /etc/systemd/system/robomimic_camera.service
```

Contenido igual al de CORE, pero con:

```ini
ExecStart=/usr/local/bin/robomimic_camera_startup.sh
```

### 2. Script de inicio de camara

```bash
sudo nano /usr/local/bin/robomimic_camera_startup.sh
```

Contenido:

```bash
#!/bin/bash

# Colores
RED="\033[0;31m"
GREEN="\033[0;32m"
YELLOW="\033[0;33m"
BLUE="\033[0;34m"
NC="\033[0m" # Sin color

echo -e "${GREEN}[INFO] Cargando configuraciones de ROS...${NC}"
source /opt/ros/noetic/setup.bash
source /home/dummytool/ws_acroba/devel/setup.bash
# (cambiar la variable "X" por la IP)
export ROS_MASTER_URI=http://192.168.51.X:11311
export ROS_IP=192.168.51.X
export ROS_HOSTNAME=192.168.51.X

echo -e "${YELLOW}[INFO] Esperando a que roscore esté listo en ${ROS_MASTER_URI}...${NC}"
while true; do
  # Intenta obtener la lista de topics. Si roscore no está listo, fallará.
  if rostopic list > /dev/null 2>&1; then
    echo -e "${GREEN}[INFO] roscore está listo. Continuando con el lanzamiento de robomimic.launch...${NC}"
    break
  else
    echo -e "${YELLOW}[INFO] roscore no está listo. Reintentando en 5 segundos...${NC}"
    sleep 5
  fi
done

echo -e "${YELLOW}[INFO] Purgando logs...${NC}"
cd ~/ws_acroba
rosclean purge -y

echo -e "${BLUE}[INFO] Lanzando robomimic camera...${NC}"
# (cambiar la variable "X" por la IP)
roslaunch pylon_camera cameras_sync_X.launch

```

Hazlo ejecutable:
```bash
sudo chmod +x /usr/local/bin/robomimic_camera_startup.sh
```

### 3. Activar servicio de camara
```bash
sudo systemctl daemon-reload
sudo systemctl enable robomimic_camera.service
sudo systemctl start robomimic_camera.service
```

### 1. Crear servicio de tracking
```bash
sudo nano /etc/systemd/system/robomimic_tracking.service
```

Contenido igual al de los anteriores, con:
```ini
ExecStart=/usr/local/bin/robomimic_tracking_startup.sh
```

### 2. Script de inicio de tracking
```bash
sudo nano /usr/local/bin/robomimic_tracking_startup.sh
```

Contenido:
```bash
#!/bin/bash

# Colores
RED="\033[0;31m"
GREEN="\033[0;32m"
YELLOW="\033[0;33m"
BLUE="\033[0;34m"
NC="\033[0m" # Sin color

echo -e "${GREEN}[INFO] Cargando configuraciones de ROS...${NC}"
source /opt/ros/noetic/setup.bash
source /home/dummytool/ws_acroba/devel/setup.bash
# (cambiar la variable "X" por la IP)
export ROS_MASTER_URI=http://192.168.51.X:11311
export ROS_IP=192.168.51.X
export ROS_HOSTNAME=192.168.51.X

echo -e "${YELLOW}[INFO] Esperando a que roscore esté listo en ${ROS_MASTER_URI}...${NC}"
while true; do
  # Intenta obtener la lista de topics. Si roscore no está listo, fallará.
  if rostopic list > /dev/null 2>&1; then
    echo -e "${GREEN}[INFO] roscore está listo. Continuando con el lanzamiento de robomimic.launch...${NC}"
    break
  else
    echo -e "${YELLOW}[INFO] roscore no está listo. Reintentando en 5 segundos...${NC}"
    sleep 5
  fi
done

echo -e "${BLUE}[INFO] Lanzando robomimic tracking...${NC}"
# (cambiar la variable "X" por la IP)
rosrun skills pr_aitiip_dummy_tool_tracking.py __name:=aitiip_dummytool_tracking_X

```

Hazlo ejecutable:
```bash
sudo chmod +x /usr/local/bin/robomimic_tracking_startup.sh
```

### 3. Activar servicio de tracking
```bash
sudo systemctl daemon-reload
sudo systemctl enable robomimic_tracking.service
sudo systemctl start robomimic_tracking.service
```

### 4. Carpeta scripts

**pr_action_pin.py** contiene el código que habilita el PIN que se utilizará para dar las instrucciones de grabar/detener el tracking
**pr_action_robot_feria_barcelona.py** contiene el código de los PINES habilitados que publican el ID para ejecutar trayectorias [1,2,3,4]

---

## ⏰ Sincronización de Hora

Las Jetson sincronizan la hora usando Chrony. Se usan dos portátiles como servidores NTP.

### 1. Instalar Chrony
```bash
sudo apt install chrony
```

### 2. Configurar `/etc/chrony/chrony.conf`

#### En Jetson:
```bash
server 192.168.51.229 iburst
allow 192.168.51.0/24
local stratum 10
```

#### En portátiles:
```bash
server 192.168.51.229 iburst
```

Reiniciar servicio:
```bash
sudo systemctl restart chrony
```

### 3. Verificar sincronización
```bash
chronyc sources -v
```

Debe mostrar una línea con `^*` para indicar fuente activa.

---

## ⚡ Solución de Problemas

### 🔧 El servicio no inicia:
```bash
/usr/local/bin/robomimic_startup.sh
sudo systemctl start robomimic_core.service
```

### 🛑 Detener servicio:
```bash
sudo systemctl stop robomimic_core.service
```

### 🔄 Reiniciar servicio:
```bash
sudo systemctl restart robomimic_core.service
```

---

## 📊 Logs y Monitoreo

### 📜 Ver logs en tiempo real:
```bash
journalctl -u robomimic_core.service --follow
```

### 🔍 Log directo desde ROS:
```bash
tail -f /home/dummytool/.ros/log/latest/gp7-rutina_robomimic-13.log | grep "[rosout]"
```

---

## 📄 Licencia
Este proyecto es propiedad de **AITIIP** y tiene licencia **privada**.

---

📧 Para dudas técnicas, contactar con el equipo de **AITIIP**.

