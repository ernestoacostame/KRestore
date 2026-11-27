/****************************************************************************
** Meta object code from reading C++ file 'snapshotmanager.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/snapshotmanager.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'snapshotmanager.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.12.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN15SnapshotManagerE_t {};
} // unnamed namespace

template <> constexpr inline auto SnapshotManager::qt_create_metaobjectdata<qt_meta_tag_ZN15SnapshotManagerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "SnapshotManager",
        "activeSnapshotIdChanged",
        "",
        "busyChanged",
        "statusMessageChanged",
        "scriptRunningChanged",
        "scriptOutputChanged",
        "operationFinished",
        "success",
        "message",
        "scriptFinished",
        "exitCode",
        "refresh",
        "createSnapshot",
        "name",
        "description",
        "includeThemes",
        "includeIcons",
        "captureScreenshot",
        "retakeScreenshot",
        "id",
        "setCustomPreview",
        "imagePath",
        "applySnapshot",
        "deleteSnapshot",
        "renameSnapshot",
        "newName",
        "newDescription",
        "reloadPlasma",
        "runCustomizationScript",
        "scriptPath",
        "createBackupFirst",
        "stopCustomizationScript",
        "clearScriptOutput",
        "inspectCurrentConfig",
        "QVariantMap",
        "snapshots",
        "SnapshotModel*",
        "activeSnapshotId",
        "busy",
        "statusMessage",
        "defaultScriptPath",
        "scriptRunning",
        "scriptOutput"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'activeSnapshotIdChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'busyChanged'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'statusMessageChanged'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'scriptRunningChanged'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'scriptOutputChanged'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'operationFinished'
        QtMocHelpers::SignalData<void(bool, const QString &)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 8 }, { QMetaType::QString, 9 },
        }}),
        // Signal 'scriptFinished'
        QtMocHelpers::SignalData<void(int)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 11 },
        }}),
        // Method 'refresh'
        QtMocHelpers::MethodData<void()>(12, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'createSnapshot'
        QtMocHelpers::MethodData<void(const QString &, const QString &, bool, bool, bool)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 14 }, { QMetaType::QString, 15 }, { QMetaType::Bool, 16 }, { QMetaType::Bool, 17 },
            { QMetaType::Bool, 18 },
        }}),
        // Method 'createSnapshot'
        QtMocHelpers::MethodData<void(const QString &, const QString &, bool, bool)>(13, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { QMetaType::QString, 14 }, { QMetaType::QString, 15 }, { QMetaType::Bool, 16 }, { QMetaType::Bool, 17 },
        }}),
        // Method 'retakeScreenshot'
        QtMocHelpers::MethodData<void(const QString &)>(19, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 20 },
        }}),
        // Method 'setCustomPreview'
        QtMocHelpers::MethodData<void(const QString &, const QString &)>(21, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 20 }, { QMetaType::QString, 22 },
        }}),
        // Method 'applySnapshot'
        QtMocHelpers::MethodData<void(const QString &)>(23, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 20 },
        }}),
        // Method 'deleteSnapshot'
        QtMocHelpers::MethodData<void(const QString &)>(24, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 20 },
        }}),
        // Method 'renameSnapshot'
        QtMocHelpers::MethodData<void(const QString &, const QString &, const QString &)>(25, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 20 }, { QMetaType::QString, 26 }, { QMetaType::QString, 27 },
        }}),
        // Method 'reloadPlasma'
        QtMocHelpers::MethodData<void()>(28, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'runCustomizationScript'
        QtMocHelpers::MethodData<void(const QString &, bool)>(29, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 30 }, { QMetaType::Bool, 31 },
        }}),
        // Method 'stopCustomizationScript'
        QtMocHelpers::MethodData<void()>(32, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'clearScriptOutput'
        QtMocHelpers::MethodData<void()>(33, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'inspectCurrentConfig'
        QtMocHelpers::MethodData<QVariantMap() const>(34, 2, QMC::AccessPublic, 0x80000000 | 35),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'snapshots'
        QtMocHelpers::PropertyData<SnapshotModel*>(36, 0x80000000 | 37, QMC::DefaultPropertyFlags | QMC::EnumOrFlag | QMC::Constant),
        // property 'activeSnapshotId'
        QtMocHelpers::PropertyData<QString>(38, QMetaType::QString, QMC::DefaultPropertyFlags, 0),
        // property 'busy'
        QtMocHelpers::PropertyData<bool>(39, QMetaType::Bool, QMC::DefaultPropertyFlags, 1),
        // property 'statusMessage'
        QtMocHelpers::PropertyData<QString>(40, QMetaType::QString, QMC::DefaultPropertyFlags, 2),
        // property 'defaultScriptPath'
        QtMocHelpers::PropertyData<QString>(41, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'scriptRunning'
        QtMocHelpers::PropertyData<bool>(42, QMetaType::Bool, QMC::DefaultPropertyFlags, 3),
        // property 'scriptOutput'
        QtMocHelpers::PropertyData<QString>(43, QMetaType::QString, QMC::DefaultPropertyFlags, 4),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<SnapshotManager, qt_meta_tag_ZN15SnapshotManagerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject SnapshotManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15SnapshotManagerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15SnapshotManagerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN15SnapshotManagerE_t>.metaTypes,
    nullptr
} };

void SnapshotManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<SnapshotManager *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->activeSnapshotIdChanged(); break;
        case 1: _t->busyChanged(); break;
        case 2: _t->statusMessageChanged(); break;
        case 3: _t->scriptRunningChanged(); break;
        case 4: _t->scriptOutputChanged(); break;
        case 5: _t->operationFinished((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 6: _t->scriptFinished((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 7: _t->refresh(); break;
        case 8: _t->createSnapshot((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[5]))); break;
        case 9: _t->createSnapshot((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[4]))); break;
        case 10: _t->retakeScreenshot((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 11: _t->setCustomPreview((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 12: _t->applySnapshot((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 13: _t->deleteSnapshot((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 14: _t->renameSnapshot((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 15: _t->reloadPlasma(); break;
        case 16: _t->runCustomizationScript((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 17: _t->stopCustomizationScript(); break;
        case 18: _t->clearScriptOutput(); break;
        case 19: { QVariantMap _r = _t->inspectCurrentConfig();
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (SnapshotManager::*)()>(_a, &SnapshotManager::activeSnapshotIdChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (SnapshotManager::*)()>(_a, &SnapshotManager::busyChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (SnapshotManager::*)()>(_a, &SnapshotManager::statusMessageChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (SnapshotManager::*)()>(_a, &SnapshotManager::scriptRunningChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (SnapshotManager::*)()>(_a, &SnapshotManager::scriptOutputChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (SnapshotManager::*)(bool , const QString & )>(_a, &SnapshotManager::operationFinished, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (SnapshotManager::*)(int )>(_a, &SnapshotManager::scriptFinished, 6))
            return;
    }
    if (_c == QMetaObject::RegisterPropertyMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 0:
            *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< SnapshotModel* >(); break;
        }
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<SnapshotModel**>(_v) = _t->snapshots(); break;
        case 1: *reinterpret_cast<QString*>(_v) = _t->activeSnapshotId(); break;
        case 2: *reinterpret_cast<bool*>(_v) = _t->busy(); break;
        case 3: *reinterpret_cast<QString*>(_v) = _t->statusMessage(); break;
        case 4: *reinterpret_cast<QString*>(_v) = _t->defaultScriptPath(); break;
        case 5: *reinterpret_cast<bool*>(_v) = _t->scriptRunning(); break;
        case 6: *reinterpret_cast<QString*>(_v) = _t->scriptOutput(); break;
        default: break;
        }
    }
}

const QMetaObject *SnapshotManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *SnapshotManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15SnapshotManagerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int SnapshotManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 20)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 20;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 20)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 20;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void SnapshotManager::activeSnapshotIdChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void SnapshotManager::busyChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void SnapshotManager::statusMessageChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void SnapshotManager::scriptRunningChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void SnapshotManager::scriptOutputChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void SnapshotManager::operationFinished(bool _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1, _t2);
}

// SIGNAL 6
void SnapshotManager::scriptFinished(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}
QT_WARNING_POP
