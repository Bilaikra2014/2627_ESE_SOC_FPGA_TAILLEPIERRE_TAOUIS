[200~/debootstrap/debootstrap --second-stage~
/debootstrap/debootstrap --second-stage
exec /bin/bash -i
apt install vim -y
echo "de10-at" > /etc/hostname
passwd
passwd
cat << 'EOF' >> /etc/fstab
none    /tmp    tmpfs   defaults,noatime,mode=1777  0   0
/dev/mmcblk0p2  /   ext4    defaults    0   1
EOF

systemctl enable serial-getty@ttyS0.service
apt install locales -y
export PATH=$PATH:/usr/sbin
dpkg-reconfigure locales
dpkg-reconfigure locales
cat << 'EOF' >> /etc/network/interfaces

auto lo end0
iface lo inet loopback

allow-hotplug end0
iface end0 inet dhcp
EOF

apt install openssh-server -y
tail -n 3 /etc/ssh/sshd_config
tail -n 6 /etc/network/interfaces
apt install haveged net-tools build-essential device-tree-compiler -y
exit
