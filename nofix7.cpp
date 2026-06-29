#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class SlotParkir{
public:
    string plat;
    string jenis;
    int jamMasuk;
    int menitMasuk;
    bool terisi;

    SlotParkir(){
        plat="";
        jenis="";
        jamMasuk=0;
        menitMasuk=0;
        terisi=false;
    }
};

class Riwayat{
public:
    string plat;
    string jenis;
    int biaya;
};

class Petugas;

class Admin{
public:

    bool loginAdmin(){

        string user,pass;

        cout<<"\n===== LOGIN ADMIN =====\n";

        cout<<"Username : ";
        cin>>user;

        cout<<"Password : ";
        cin>>pass;

        return(user=="admin" && pass=="123");
    }

    void laporan(Petugas &p);
};

class Petugas{

public:

    SlotParkir parkir[3][5];
    Riwayat dataRiwayat[100];

    int jumlahRiwayat=0;
    int totalMasuk=0;
    int totalMotor=0;
    int totalMobil=0;
    int totalPendapatan=0;

    bool loginPetugas(){

        string user,pass;

        cout<<"\n===== LOGIN PETUGAS =====\n";

        cout<<"Username : ";
        cin>>user;

        cout<<"Password : ";
        cin>>pass;

        return(user=="petugas" && pass=="123");
    }

    void tampilDenah(){

        cout<<"\n========== DENAH PARKIR ==========\n";

        for(int i=0;i<3;i++){

            cout<<"Lantai "<<i+1<<" : ";

            for(int j=0;j<5;j++){

                if(parkir[i][j].terisi)
                    cout<<"[X] ";
                else
                    cout<<"[K] ";
            }

            cout<<endl;
        }
    }

       void kendaraanMasuk(){

    string plat;
    string jenis;

    int lantai;
    int slot;

    cin.ignore(1000,'\n');

    cout<<"\n===== KENDARAAN MASUK =====\n";

    cout<<"Plat Nomor : ";
    getline(cin,plat);

    cout<<"Jenis Kendaraan (motor/mobil) : ";
    cin>>jenis;

    tampilDenah();

    cout<<"Pilih Lantai : ";
    cin>>lantai;

    cout<<"Pilih Slot : ";
    cin>>slot;

    if(lantai<1 || lantai>3 || slot<1 || slot>5){

        cout<<"Slot tidak valid!\n";
        return;
    }

    lantai--;
    slot--;

    if(parkir[lantai][slot].terisi){

        cout<<"Slot sudah terisi!\n";
        return;
    }

    cout<<"Jam Masuk : ";
    cin>>parkir[lantai][slot].jamMasuk;

    cout<<"Menit Masuk : ";
    cin>>parkir[lantai][slot].menitMasuk;

    parkir[lantai][slot].plat=plat;
    parkir[lantai][slot].jenis=jenis;
    parkir[lantai][slot].terisi=true;

    totalMasuk++;

    if(jenis=="motor")
        totalMotor++;
    else
        totalMobil++;

    // ==========================
    // SIMPAN KE parkir.txt
    // ==========================
    ofstream parkirFile("parkir.txt");

    for(int i=0;i<3;i++){

        for(int j=0;j<5;j++){

            if(parkir[i][j].terisi){

                parkirFile
                << "Plat    : " << parkir[i][j].plat << endl
                << "Jenis   : " << parkir[i][j].jenis << endl
                << "Lantai  : " << i+1 << endl
                << "Slot    : " << j+1 << endl
                << "Jam Masuk : ";

                if(parkir[i][j].jamMasuk<10)
                    parkirFile<<"0";

                parkirFile<<parkir[i][j].jamMasuk<<":";

                if(parkir[i][j].menitMasuk<10)
                    parkirFile<<"0";

                parkirFile<<parkir[i][j].menitMasuk<<endl;

                parkirFile
                <<"--------------------------"<<endl;
            }
        }
    }

    parkirFile.close();

    cout<<"\nKendaraan berhasil masuk.\n";
    simpanParkir();
}


   void kendaraanKeluar(){

    string cari;

    cin.ignore(1000,'\n');

    cout<<"\nPlat Kendaraan : ";
    getline(cin,cari);

    bool ditemukan=false;

    for(int i=0;i<3;i++){

        for(int j=0;j<5;j++){

            if(parkir[i][j].terisi &&
               parkir[i][j].plat==cari){

                ditemukan=true;

                int jamKeluar,menitKeluar;
                string transaksi;
                string operatorParkir;
                string shift;

                cout<<"Jam Keluar : ";
                cin>>jamKeluar;

                cout<<"Menit Keluar : ";
                cin>>menitKeluar;

                cin.ignore(1000,'\n');

                cout<<"Jenis Transaksi : ";
                getline(cin,transaksi);

                cout<<"Operator : ";
                getline(cin,operatorParkir);

                cout<<"Shift : ";
                getline(cin,shift);

                int masuk=
                parkir[i][j].jamMasuk*60+
                parkir[i][j].menitMasuk;

                int keluar=
                jamKeluar*60+
                menitKeluar;

                int selisih=keluar-masuk;

                if(selisih<0)
                    selisih+=1440;

                int jam=selisih/60;
                int menit=selisih%60;

                int totalJam=jam;

                if(menit>0)
                    totalJam++;

                int biaya;

                if(parkir[i][j].jenis=="motor"){

                    if(totalJam<=1)
                        biaya=2000;
                    else
                        biaya=2000+((totalJam-1)*1000);
                }
                else{

                    if(totalJam<=1)
                        biaya=3000;
                    else
                        biaya=3000+((totalJam-1)*2000);
                }

                totalPendapatan+=biaya;

                dataRiwayat[jumlahRiwayat].plat=
                parkir[i][j].plat;

                dataRiwayat[jumlahRiwayat].jenis=
                parkir[i][j].jenis;

                dataRiwayat[jumlahRiwayat].biaya=
                biaya;

                jumlahRiwayat++;

                cout<<"\n";
                cout<<"=====================================\n";
                cout<<"         STRUK PARKIR CPP\n";
                cout<<"=====================================\n";
                cout<<"Jenis Transaksi : "<<transaksi<<endl;
                cout<<"Jenis Kendaraan : "<<parkir[i][j].jenis<<endl;
                cout<<"Plat Nomor      : "<<parkir[i][j].plat<<endl;
                cout<<"Jam Masuk       : ";

                if(parkir[i][j].jamMasuk<10) cout<<"0";
                cout<<parkir[i][j].jamMasuk<<":";
                if(parkir[i][j].menitMasuk<10) cout<<"0";
                cout<<parkir[i][j].menitMasuk<<endl;

                cout<<"Jam Keluar      : ";
                if(jamKeluar<10) cout<<"0";
                cout<<jamKeluar<<":";
                if(menitKeluar<10) cout<<"0";
                cout<<menitKeluar<<endl;

                cout<<"Lama Parkir     : "<<jam<<" Jam "<<menit<<" Menit"<<endl;
                cout<<"Biaya           : Rp "<<biaya<<endl;
                cout<<"-------------------------------------\n";
                cout<<"Operator        : "<<operatorParkir<<endl;
                cout<<"Shift           : "<<shift<<endl;
                cout<<"-------------------------------------\n";
                cout<<"Tarif parkir sudah termasuk pajak\n";
                cout<<"Hati-hati di jalan\n";
                cout<<"Terima kasih\n";
                cout<<"=====================================\n";

                // ===========================
                // SIMPAN STRUK
                // ===========================

                ofstream struk("struk.txt",ios::app);

                struk<<"=====================================\n";
                struk<<"         STRUK PARKIR CPP\n";
                struk<<"=====================================\n";
                struk<<"Jenis Transaksi : "<<transaksi<<endl;
                struk<<"Jenis Kendaraan : "<<parkir[i][j].jenis<<endl;
                struk<<"Plat Nomor      : "<<parkir[i][j].plat<<endl;
                struk<<"Jam Masuk       : "
                     <<parkir[i][j].jamMasuk<<":"
                     <<parkir[i][j].menitMasuk<<endl;
                struk<<"Jam Keluar      : "
                     <<jamKeluar<<":"
                     <<menitKeluar<<endl;
                struk<<"Lama Parkir     : "
                     <<jam<<" Jam "<<menit<<" Menit"<<endl;
                struk<<"Biaya           : Rp "<<biaya<<endl;
                struk<<"Operator        : "<<operatorParkir<<endl;
                struk<<"Shift           : "<<shift<<endl;
                struk<<"=====================================\n\n";

                struk.close();

                // kendaraan keluar
                parkir[i][j]=SlotParkir();
                simpanParkir();
				simpanLaporan();
                

                // ===========================
                // UPDATE parkir.txt
                // ===========================

                ofstream parkirFile("parkir.txt");

                for(int a=0;a<3;a++){

                    for(int b=0;b<5;b++){

                        if(parkir[a][b].terisi){

                            parkirFile
                            <<"Plat    : "<<parkir[a][b].plat<<endl
                            <<"Jenis   : "<<parkir[a][b].jenis<<endl
                            <<"Lantai  : "<<a+1<<endl
                            <<"Slot    : "<<b+1<<endl
                            <<"--------------------------"<<endl;
                        }
                    }
                }

                parkirFile.close();

                // ===========================
                // UPDATE laporan.txt
                // ===========================

                ofstream laporan("laporan.txt");

                laporan<<"===== LAPORAN PARKIR =====\n";
                laporan<<"Total Kendaraan Masuk : "<<totalMasuk<<endl;
                laporan<<"Total Motor : "<<totalMotor<<endl;
                laporan<<"Total Mobil : "<<totalMobil<<endl;
                laporan<<"Total Pendapatan : Rp "<<totalPendapatan<<endl;

                laporan<<"\n===== KENDARAAN SEDANG PARKIR =====\n";

                bool kosong=true;

                for(int a=0;a<3;a++){

                    for(int b=0;b<5;b++){

                        if(parkir[a][b].terisi){

                            kosong=false;

                            laporan<<"Plat    : "<<parkir[a][b].plat<<endl;
                            laporan<<"Jenis   : "<<parkir[a][b].jenis<<endl;
                            laporan<<"Lantai  : "<<a+1<<endl;
                            laporan<<"Slot    : "<<b+1<<endl;
                            laporan<<"--------------------------\n";
                        }
                    }
                }

                if(kosong)
                    laporan<<"Tidak ada kendaraan yang sedang parkir.\n";

                laporan<<"\n===== RIWAYAT =====\n";
                laporan<<"-------------------------------------\n";
                laporan<<"No\tPlat\tJenis\tBiaya\n";
                laporan<<"-------------------------------------\n";

                for(int k=0;k<jumlahRiwayat;k++){

                    laporan<<k+1<<"\t"
                           <<dataRiwayat[k].plat<<"\t"
                           <<dataRiwayat[k].jenis<<"\tRp "
                           <<dataRiwayat[k].biaya<<endl;
                }

                laporan<<"-------------------------------------\n";

                laporan.close();

                return;
            }
        }
    }

    if(!ditemukan)
        cout<<"Kendaraan tidak ditemukan.\n";
}

void cariKendaraan(){

    cin.ignore(1000,'\n');

    string cari;

    cout<<"\nMasukkan Plat Nomor : ";
    getline(cin,cari);

    ifstream file("parkir.txt");

    if(!file){

        cout<<"Data parkir tidak tersedia.\n";
        return;
    }

    string baris;
    bool ditemukan=false;

    while(getline(file,baris)){

        if(baris.find("Plat")!=string::npos){

            string plat=baris.substr(baris.find(":")+2);

            string jenis;
            string lantai;
            string slot;
            string jam;

            getline(file,jenis);
            getline(file,lantai);
            getline(file,slot);
            getline(file,jam);

            if(plat==cari){

                cout<<"\n===== DATA KENDARAAN =====\n";
                cout<<baris<<endl;
                cout<<jenis<<endl;
                cout<<lantai<<endl;
                cout<<slot<<endl;
                cout<<jam<<endl;

                ditemukan=true;
                break;
            }
        }
    }

    file.close();

    if(!ditemukan)
        cout<<"Kendaraan tidak ditemukan.\n";
}

void menuPetugas(){

    int pilih;

    do{

        cout<<"\n========== MENU PETUGAS ==========\n";
        cout<<"1. Kendaraan Masuk\n";
        cout<<"2. Kendaraan Keluar\n";
        cout<<"3. Cari Kendaraan\n";
        cout<<"4. Lihat Denah Parkir\n";
        cout<<"5. Logout\n";
        cout<<"Pilih : ";
        cin>>pilih;

        switch(pilih){

        case 1:
            kendaraanMasuk();
            break;

        case 2:
            kendaraanKeluar();
            break;

        case 3:
            cariKendaraan();
            break;

        case 4:
            tampilDenah();
            break;

        case 5:
            cout<<"\nLogout berhasil.\n";
            break;

        default:
            cout<<"\nMenu tidak tersedia.\n";
        }

    }while(pilih!=5);
}
void simpanParkir(){

    ofstream file("parkir.txt");

    for(int i=0;i<3;i++){

        for(int j=0;j<5;j++){

            if(parkir[i][j].terisi){

                file<<"Plat    : "<<parkir[i][j].plat<<endl;
                file<<"Jenis   : "<<parkir[i][j].jenis<<endl;
                file<<"Lantai  : "<<i+1<<endl;
                file<<"Slot    : "<<j+1<<endl;

                file<<"Jam Masuk : ";

                if(parkir[i][j].jamMasuk<10)
                    file<<"0";

                file<<parkir[i][j].jamMasuk<<":";

                if(parkir[i][j].menitMasuk<10)
                    file<<"0";

                file<<parkir[i][j].menitMasuk<<endl;

                file<<"--------------------------"<<endl;
            }
        }
    }

    file.close();
}
void simpanLaporan(){

    ofstream laporan("laporan.txt");

    laporan<<"===== LAPORAN PARKIR =====\n";

    laporan<<"Total Kendaraan Masuk : "
           <<totalMasuk<<endl;

    laporan<<"Total Motor : "
           <<totalMotor<<endl;

    laporan<<"Total Mobil : "
           <<totalMobil<<endl;

    laporan<<"Total Pendapatan : Rp "
           <<totalPendapatan<<endl;

    laporan<<"\n===== KENDARAAN SEDANG PARKIR =====\n";

    bool kosong=true;

    for(int i=0;i<3;i++){

        for(int j=0;j<5;j++){

            if(parkir[i][j].terisi){

                kosong=false;

                laporan<<"Plat    : "
                       <<parkir[i][j].plat<<endl;

                laporan<<"Jenis   : "
                       <<parkir[i][j].jenis<<endl;

                laporan<<"Lantai  : "
                       <<i+1<<endl;

                laporan<<"Slot    : "
                       <<j+1<<endl;

                laporan<<"--------------------------\n";
            }
        }
    }

    if(kosong)
        laporan<<"Tidak ada kendaraan yang sedang parkir.\n";

    laporan<<"\n===== RIWAYAT =====\n";

    laporan<<"-------------------------------------\n";
    laporan<<"No\tPlat\tJenis\tBiaya\n";
    laporan<<"-------------------------------------\n";

    for(int i=0;i<jumlahRiwayat;i++){

        laporan<<i+1<<"\t"
               <<dataRiwayat[i].plat<<"\t"
               <<dataRiwayat[i].jenis<<"\tRp "
               <<dataRiwayat[i].biaya<<endl;
    }

    laporan<<"-------------------------------------\n";

    laporan.close();
}

};

class Pelanggan{
public:

    bool loginPelanggan(){

        string user,pass;

        cout<<"\n===== LOGIN PELANGGAN =====\n";

        cout<<"Username : ";
        cin>>user;

        cout<<"Password : ";
        cin>>pass;

        return(user=="pelanggan" && pass=="123");
    }

    void lihatTarif(){

        cout<<"\n===== TARIF PARKIR =====\n";

        cout<<"Motor\n";
        cout<<"1 Jam Pertama  : Rp 2000\n";
        cout<<"Jam Berikutnya : Rp 1000\n\n";

        cout<<"Mobil\n";
        cout<<"1 Jam Pertama  : Rp 3000\n";
        cout<<"Jam Berikutnya : Rp 2000\n";
    }

    void menuPelanggan(Petugas &p){

        int pilih;

        do{

            cout<<"\n===== MENU PELANGGAN =====\n";
            cout<<"1. Lihat Tarif\n";
            cout<<"2. Lihat Slot Parkir\n";
            cout<<"3. Cari Kendaraan\n";
            cout<<"4. Logout\n";
            cout<<"Pilih : ";
            cin>>pilih;

            switch(pilih){

            case 1:
                lihatTarif();
                break;

            case 2:
                p.tampilDenah();
                break;

            case 3:
                p.cariKendaraan();
                break;

            case 4:
                cout<<"Logout berhasil.\n";
                break;

            default:
                cout<<"Menu tidak tersedia.\n";
            }

        }while(pilih!=4);
    }
};

void Admin::laporan(Petugas &p){

    cout<<"\n===== LAPORAN PARKIR =====\n";

    cout<<"Total Kendaraan Masuk : "
        <<p.totalMasuk<<endl;

    cout<<"Total Motor : "
        <<p.totalMotor<<endl;

    cout<<"Total Mobil : "
        <<p.totalMobil<<endl;

    cout<<"Total Pendapatan : Rp "
        <<p.totalPendapatan<<endl;

    cout<<"\n===== KENDARAAN SEDANG PARKIR =====\n";

    bool kosong=true;

    for(int i=0;i<3;i++){

        for(int j=0;j<5;j++){

            if(p.parkir[i][j].terisi){

                kosong=false;

                cout<<"Plat    : "
                    <<p.parkir[i][j].plat<<endl;

                cout<<"Jenis   : "
                    <<p.parkir[i][j].jenis<<endl;

                cout<<"Lantai  : "
                    <<i+1<<endl;

                cout<<"Slot    : "
                    <<j+1<<endl;

                cout<<"--------------------------\n";
            }
        }
    }

    if(kosong)
        cout<<"Tidak ada kendaraan yang sedang parkir.\n";

    cout<<"\n===== RIWAYAT =====\n";

    cout<<"-------------------------------------\n";
    cout<<"No\tPlat\tJenis\tBiaya\n";
    cout<<"-------------------------------------\n";

    for(int i=0;i<p.jumlahRiwayat;i++){

        cout<<i+1<<"\t"
            <<p.dataRiwayat[i].plat<<"\t"
            <<p.dataRiwayat[i].jenis<<"\tRp "
            <<p.dataRiwayat[i].biaya<<endl;
    }

    cout<<"-------------------------------------\n";
}

void menuAdmin(Admin &admin,Petugas &petugas){

    int pilih;

    do{

        cout<<"\n===== MENU ADMIN =====\n";
        cout<<"1. Lihat Laporan\n";
        cout<<"2. Logout\n";
        cout<<"Pilih : ";
        cin>>pilih;

        switch(pilih){

        case 1:
            admin.laporan(petugas);
            break;

        case 2:
            cout<<"Logout berhasil.\n";
            break;

        default:
            cout<<"Menu tidak tersedia.\n";
        }

    }while(pilih!=2);
}

int main(){

    Admin admin;
    Petugas petugas;
    Pelanggan pelanggan;

    int pilih;

    do{

        cout<<"\n========== SISTEM PARKIR ==========\n";
        cout<<"1. Login Admin\n";
        cout<<"2. Login Petugas\n";
        cout<<"3. Login Pelanggan\n";
        cout<<"4. Keluar\n";
        cout<<"Pilih : ";
        cin>>pilih;

        switch(pilih){

        case 1:

            if(admin.loginAdmin())
                menuAdmin(admin,petugas);
            else
                cout<<"Login gagal.\n";

            break;

        case 2:

            if(petugas.loginPetugas())
                petugas.menuPetugas();
            else
                cout<<"Login gagal.\n";

            break;

        case 3:

            if(pelanggan.loginPelanggan())
                pelanggan.menuPelanggan(petugas);
            else
                cout<<"Login gagal.\n";

            break;

        case 4:

            cout<<"\nProgram selesai.\n";
            break;

        default:

            cout<<"\nPilihan tidak tersedia.\n";
        }

    }while(pilih!=4);

    return 0;
}
