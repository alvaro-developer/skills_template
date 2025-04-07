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

4. Compila el proyecto:
```bash
cd ~/ws_acroba/
catkin build
```

---

# 🚀 Configuración de Servicios en Jetsons

Las celdas se dividen en roles:
- **CORE** (Control del robot)
- **UI** (UI del robot)
- **CAMERA** (Captura de imagen)
- **TRACKING** (Seguimiento con cámaras tracking)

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
# export ROS_MASTER_URI=http://192.168.51.X:11311
# export ROS_IP=192.168.51.X
# export ROS_HOSTNAME=192.168.51.X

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

## 🤖 Jetson ROBOT

### 1. Crear servicio systemd

```sh
sudo nano /usr/local/bin/robomimic_startup.sh
```

Contenido del script:

```sh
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
#export ROS_MASTER_URI=http://192.168.51.X:11311
#export ROS_IP=192.168.51.X
#export ROS_HOSTNAME=192.168.51.X

echo -e "${YELLOW}[INFO] Iniciando roscore en segundo plano...${NC}"
roscore &
# Espera unos segundos para que roscore arranque correctamente
sleep 10

echo -e "${BLUE}[INFO] Lanzando robomimic.launch...${NC}"
roslaunch robomimic_code robomimic.launch

echo -e "${RED}[INFO] Script de inicio finalizado.${NC}"
```

Puedes añadir esperas automaticas como:

- Espera por roscore:

```sh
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
```

- Espera por GP7:

```sh
echo -e "${YELLOW}[INFO] Esperando a que los nodos /gp7/ estén activos...${NC}"
while true; do
  # Obtiene la lista de nodos y filtra los que empiezan por /gp7/
  gp7_nodes=$(rosnode list | grep "^/gp7/")
  # Comprueba si la variable gp7_nodes no está vacía (es decir, se encontraron nodos /gp7/)
  if [ -n "$gp7_nodes" ]; then
    echo -e "${GREEN}[INFO] Se encontraron nodos /gp7/. Continuando con el lanzamiento de rviz...${NC}"
    break
  else
    echo -e "${YELLOW}[INFO] No se encontraron nodos /gp7/. Reintentando en 5 segundos...${NC}"
    sleep 5
  fi
done
```

Hacerlo ejecutable:

```sh
sudo chmod +x /usr/local/bin/robomimic_startup.sh
```

### **3. Habilitar y Ejecutar el Servicio**

```sh
sudo systemctl daemon-reload
sudo systemctl enable robomimic.service
sudo systemctl start robomimic.service
systemctl status robomimic.service
```

### **4. Verificar el Estado del Servicio**

```sh
systemctl status robomimic.service
journalctl -u robomimic.service --follow
```

### **5. Reiniciar y Verificar**

```sh
sudo reboot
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
# export ROS_MASTER_URI=http://192.168.51.X:11311
# export ROS_IP=192.168.51.X
# export ROS_HOSTNAME=192.168.51.X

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

### 1. Crear servicio

```bash
sudo nano /etc/systemd/system/robomimic_camera.service
```

Contenido igual al de CORE, pero con:

```ini
ExecStart=/usr/local/bin/robomimic_camera_startup.sh
```

### 2. Script de inicio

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
# export ROS_MASTER_URI=http://192.168.51.X:11311
# export ROS_IP=192.168.51.X
# export ROS_HOSTNAME=192.168.51.X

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
# roslaunch pylon_camera cameras_sync_X.launch
```

Hazlo ejecutable:
```bash
sudo chmod +x /usr/local/bin/robomimic_camera_startup.sh
```

### 3. Activar servicio
```bash
sudo systemctl daemon-reload
sudo systemctl enable robomimic_camera.service
sudo systemctl start robomimic_camera.service
```

---

## 🔍 Jetson TRACKING

### 1. Crear servicio
```bash
sudo nano /etc/systemd/system/robomimic_tracking.service
```

Contenido igual al de los anteriores, con:
```ini
ExecStart=/usr/local/bin/robomimic_tracking_startup.sh
```

### 2. Script de inicio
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
# export ROS_MASTER_URI=http://192.168.51.X:11311
# export ROS_IP=192.168.51.X
# export ROS_HOSTNAME=192.168.51.X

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
# rosrun skills pr_aitiip_dummy_tool_tracking.py __name:=aitiip_dummytool_tracking_X
```

Hazlo ejecutable:
```bash
sudo chmod +x /usr/local/bin/robomimic_tracking_startup.sh
```

### 3. Activar servicio
```bash
sudo systemctl daemon-reload
sudo systemctl enable robomimic_tracking.service
sudo systemctl start robomimic_tracking.service
```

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
server 192.168.51.201 iburst
server 192.168.51.203 iburst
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

## ⌛ Evitar pérdida de hora en Jetson

1. Instalar fake-hwclock:
```bash
sudo apt install fake-hwclock
```

2. Habilitar guardado en apagado:
```bash
sudo systemctl enable fake-hwclock
```

3. Crear servicio de apagado:
```bash
sudo nano /etc/systemd/system/fake-hwclock-save.service
```

Contenido:
```ini
[Unit]
Description=Save fake hardware clock on shutdown
DefaultDependencies=no
Before=shutdown.target

[Service]
Type=oneshot
ExecStart=/sbin/fake-hwclock save

[Install]
WantedBy=shutdown.target
```

Activar:
```bash
sudo systemctl enable fake-hwclock-save
```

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

