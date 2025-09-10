#include <QCoreApplication>
#include <QTextStream>
#include <QVector>

#include <QJsonArray>
#include <QJsonDocument>
#include <QFile>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    QTextStream in(stdin);
    QTextStream out(stdout);
    QTextStream err(stderr);
    QString input;
    float ch;
    bool ok;

    QVector<float> vect;

    do {
    do {
        out<<"Input Number"<<endl;
        out.flush();
        in >>input;
        //ch = static_cast<float>(input);
        ch = input.toFloat(&ok);
        if(!ok||input.isEmpty()){
            err<<"Error! Input number again\n"<<endl;
            err.flush();
        }
    } while (!ok);
    out<<"RESPECT "<<ch<<" IS FLOAT\n";
    vect.append(ch);
    out<<"Are you want input number yet?(press N, if no)\n";
    out.flush();
    in.readLine();
    in>>input;

    } while (!(input=="n"||input=="N"));
    out <<"YOU GO OUT!!!\n";
    out.flush();

    out <<"The next mission: create array for file.json and create .json file\n";

    out.flush();

    QJsonArray mass;
    for(auto v : vect){
        mass.append(v);
    }


    QFile jsFile("list.json");
    if(!jsFile.open(QIODevice::WriteOnly)){
        err <<"No open or create and open list.json.\n";
        return 1;
    }

    QJsonDocument doc(mass);
    jsFile.write(doc.toJson());
    jsFile.close();

    out <<"The next mission: write data from list.json in QVariant mass.\n";
    out.flush();

    QJsonDocument doc_1;
    QFile jsFile_1("list.json");

    if(!jsFile_1.open(QIODevice::ReadOnly))
    {
        err<<"Error! no open list.json.\n";
        out<<"Press Enter for quit.\n";
        in>>input;
        return 1;
    }

    QByteArray jsArray = jsFile_1.readAll();
    doc_1 = QJsonDocument::fromJson(jsArray);

    QVariant qvar_mass = doc_1.toVariant();
    //QVector<float> vect_1 = qvar_mass.toFloat(); не рабочий вариант

    QList<QVariant> list = qvar_mass.toList();

    QVector<float> vect_1;

    for(QVariant v : list){
        bool ok;
        vect_1.append(v.toFloat(&ok));
        if(!ok){
            err<<"Error! No converting QList<QVariant> to QVector<float>\n";
            in>>input;
            return 1;
        }
    }

    out<<"SUCCESSFULL!!! You have complited to convertion from list.json to QVector<float> back.\n";
    out.flush();

    for(float f : vect_1){
        out<<f<<" ";
        out.flush();
    }

    in>>input;
    return 0;



    return a.exec();
}
