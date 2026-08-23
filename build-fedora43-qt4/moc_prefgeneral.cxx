/****************************************************************************
** Meta object code from reading C++ file 'prefgeneral.h'
**
** Created by: The Qt Meta Object Compiler version 63 (Qt 4.8.7)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../prefgeneral.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'prefgeneral.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 63
#error "This file was generated using the moc from 4.8.7. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_KoverArtistPrefGeneral[] = {

 // content:
       6,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

       0        // eod
};

static const char qt_meta_stringdata_KoverArtistPrefGeneral[] = {
    "KoverArtistPrefGeneral\0"
};

void KoverArtistPrefGeneral::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    Q_UNUSED(_o);
    Q_UNUSED(_id);
    Q_UNUSED(_c);
    Q_UNUSED(_a);
}

const QMetaObjectExtraData KoverArtistPrefGeneral::staticMetaObjectExtraData = {
    0,  qt_static_metacall 
};

const QMetaObject KoverArtistPrefGeneral::staticMetaObject = {
    { &QFrame::staticMetaObject, qt_meta_stringdata_KoverArtistPrefGeneral,
      qt_meta_data_KoverArtistPrefGeneral, &staticMetaObjectExtraData }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &KoverArtistPrefGeneral::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *KoverArtistPrefGeneral::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *KoverArtistPrefGeneral::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_KoverArtistPrefGeneral))
        return static_cast<void*>(const_cast< KoverArtistPrefGeneral*>(this));
    return QFrame::qt_metacast(_clname);
}

int KoverArtistPrefGeneral::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QFrame::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    return _id;
}
QT_END_MOC_NAMESPACE
