/****************************************************************************
** Meta object code from reading C++ file 'mainwindow.h'
**
** Created by: The Qt Meta Object Compiler version 63 (Qt 4.8.7)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../mainwindow.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 63
#error "This file was generated using the moc from 4.8.7. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_MainWindow[] = {

 // content:
       6,       // revision
       0,       // classname
       0,    0, // classinfo
      37,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: signature, parameters, type, tag, flags
      12,   11,   11,   11, 0x0a,
      32,   28,   23,   11, 0x0a,
      43,   28,   23,   11, 0x0a,
      54,   11,   11,   11, 0x09,
      64,   11,   11,   11, 0x09,
      75,   11,   11,   11, 0x09,
      88,   11,   23,   11, 0x09,
      99,   11,   23,   11, 0x09,
     112,   11,   11,   11, 0x09,
     124,   11,   11,   11, 0x09,
     141,   11,   11,   11, 0x09,
     153,   11,   11,   11, 0x09,
     166,   11,   11,   11, 0x09,
     183,   11,   11,   11, 0x09,
     196,   11,   11,   11, 0x09,
     206,   11,   11,   11, 0x09,
     219,   11,   11,   11, 0x09,
     231,   11,   11,   11, 0x09,
     242,   11,   11,   11, 0x09,
     254,   11,   11,   11, 0x09,
     279,  274,   11,   11, 0x09,
     304,  274,   11,   11, 0x09,
     327,   11,   11,   11, 0x29,
     343,   11,   11,   11, 0x09,
     360,   11,   11,   11, 0x09,
     372,   11,   11,   11, 0x09,
     388,  383,   11,   11, 0x09,
     407,   11,   11,   11, 0x29,
     423,  383,   11,   11, 0x09,
     447,   11,   11,   11, 0x29,
     468,  383,   11,   11, 0x09,
     491,   11,   11,   11, 0x29,
     511,   11,   11,   11, 0x09,
     530,   11,   11,   11, 0x09,
     553,   11,   11,   11, 0x09,
     576,   11,   11,   11, 0x09,
     591,   11,   11,   11, 0x09,

       0        // eod
};

static const char qt_meta_stringdata_MainWindow[] = {
    "MainWindow\0\0modified()\0bool\0url\0"
    "load(KUrl)\0save(KUrl)\0fileNew()\0"
    "fileOpen()\0fileRevert()\0fileSave()\0"
    "fileSaveAs()\0filePrint()\0imageImportUrl()\0"
    "windowNew()\0discImport()\0discImportCddb()\0"
    "discExport()\0discNew()\0discDelete()\0"
    "discFront()\0discBack()\0discClear()\0"
    "searchCoverImages()\0text\0"
    "changeStatusbar(QString)\0"
    "changeCaption(QString)\0changeCaption()\0"
    "switchToTab(int)\0redisplay()\0settings()\0"
    "msec\0updatePreview(int)\0updatePreview()\0"
    "updatePreviewFront(int)\0updatePreviewFront()\0"
    "updatePreviewBack(int)\0updatePreviewBack()\0"
    "updatePreviewNow()\0updatePreviewTimeout()\0"
    "cddbQueryAudioCdDone()\0checkAudioCd()\0"
    "updateDiscsTabBar()\0"
};

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Q_ASSERT(staticMetaObject.cast(_o));
        MainWindow *_t = static_cast<MainWindow *>(_o);
        switch (_id) {
        case 0: _t->modified(); break;
        case 1: { bool _r = _t->load((*reinterpret_cast< const KUrl(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 2: { bool _r = _t->save((*reinterpret_cast< const KUrl(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 3: _t->fileNew(); break;
        case 4: _t->fileOpen(); break;
        case 5: _t->fileRevert(); break;
        case 6: { bool _r = _t->fileSave();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 7: { bool _r = _t->fileSaveAs();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 8: _t->filePrint(); break;
        case 9: _t->imageImportUrl(); break;
        case 10: _t->windowNew(); break;
        case 11: _t->discImport(); break;
        case 12: _t->discImportCddb(); break;
        case 13: _t->discExport(); break;
        case 14: _t->discNew(); break;
        case 15: _t->discDelete(); break;
        case 16: _t->discFront(); break;
        case 17: _t->discBack(); break;
        case 18: _t->discClear(); break;
        case 19: _t->searchCoverImages(); break;
        case 20: _t->changeStatusbar((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 21: _t->changeCaption((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 22: _t->changeCaption(); break;
        case 23: _t->switchToTab((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 24: _t->redisplay(); break;
        case 25: _t->settings(); break;
        case 26: _t->updatePreview((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 27: _t->updatePreview(); break;
        case 28: _t->updatePreviewFront((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 29: _t->updatePreviewFront(); break;
        case 30: _t->updatePreviewBack((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 31: _t->updatePreviewBack(); break;
        case 32: _t->updatePreviewNow(); break;
        case 33: _t->updatePreviewTimeout(); break;
        case 34: _t->cddbQueryAudioCdDone(); break;
        case 35: _t->checkAudioCd(); break;
        case 36: _t->updateDiscsTabBar(); break;
        default: ;
        }
    }
}

const QMetaObjectExtraData MainWindow::staticMetaObjectExtraData = {
    0,  qt_static_metacall 
};

const QMetaObject MainWindow::staticMetaObject = {
    { &KMainWindow::staticMetaObject, qt_meta_stringdata_MainWindow,
      qt_meta_data_MainWindow, &staticMetaObjectExtraData }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &MainWindow::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_MainWindow))
        return static_cast<void*>(const_cast< MainWindow*>(this));
    return KMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = KMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 37)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 37;
    }
    return _id;
}
QT_END_MOC_NAMESPACE
