Name: koverartist
Version: 0.7
Release: 1
Copyright: GPL
Group: Applications/Multimedia
Source: koverartist-0.7.tar.bz2
URL: http://kde-apps.org/content/show.php/KoverArtist?content=38195
Summary: CD/DVD case cover designer

%description
KoverArtist is a program for the fast creation of covers for
cd/dvd cases and boxes. The main idea behind it is to be able
to create decent looking covers with some mouseclicks.

%prep
rm -rf $RPM_BUILD_DIR/koverartist
tar jxf $RPM_SOURCE_DIR/koverartist-0.7.tar.bz2

%setup

%build
./configure -DPREFIX=/usr
make

%install
make install

%files
%doc README
/usr/bin/koverartist
