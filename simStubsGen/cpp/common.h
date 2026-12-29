#pragma once

#include <cstdint>
#include <cstddef>
#include <array>
#include <limits>
#include <string>
#include <vector>
#include <set>
#include <boost/algorithm/string.hpp>
#include <boost/assign/list_of.hpp>
#include <boost/format.hpp>

#ifdef SIM_STUBS_GEN_EIGEN
#include <Eigen/Dense>
#include <Eigen/Geometry>
#endif // SIM_STUBS_GEN_EIGEN

struct TypeTag_bool {};
struct TypeTag_int {};
struct TypeTag_long {};
struct TypeTag_handle {};
struct TypeTag_float {};
struct TypeTag_double {};
template<typename T> struct TypeTag_table {};
template<typename T> struct TypeTag_grid {};
struct TypeTag_string {};
struct TypeTag_buffer {};
struct TypeTag_vector3 {};
struct TypeTag_vector {};
struct TypeTag_matrix {};
struct TypeTag_quaternion {};
struct TypeTag_pose {};
struct TypeTag_color {};
struct TypeTag_struct {};
struct TypeTag_func {};

template<typename T>
struct Grid
{
    std::vector<int> dims;
    std::vector<T> data;
};

struct ReadOptions
{
    std::vector<size_t> minSize;
    std::vector<size_t> maxSize;

    ReadOptions& setBounds(size_t dim, size_t minSize_, size_t maxSize_)
    {
        while(minSize.size() <= dim) minSize.push_back(0);
        while(maxSize.size() <= dim) maxSize.push_back(std::numeric_limits<size_t>::max());
        minSize[dim] = minSize_;
        maxSize[dim] = maxSize_;
        return *this;
    }

    ReadOptions& setBounds(size_t dim, const std::string &s)
    {
        if(s == "*") return setBounds(dim, 0, -1);
        auto n = s.find("..");
        if(n == std::string::npos)
        {
            int f = std::stoi(s);
            return setBounds(dim, f, f);
        }
        else
        {
            std::string smin = s.substr(0, n);
            std::string smax = s.substr(n + 2);
            int min = std::stoi(smin);
            int max = smax == "*" ? -1 : std::stoi(smax);
            return setBounds(dim, min, max);
        }
    }

    ReadOptions& setBounds(const std::string &s)
    {
        if(s != "")
        {
            std::vector<std::string> ss;
            boost::split(ss, s, boost::is_any_of(", "));
            for(size_t dim = 0; dim < ss.size(); dim++)
                setBounds(dim, ss.at(dim));
        }
        return *this;
    }

    void validateTableSize(size_t sz) const
    {
        if(minSize.empty() || maxSize.empty()) return;
        if(minSize[0] == maxSize[0])
        {
            if(sz != minSize[0])
                throw sim::exception("must have exactly %d elements", minSize[0]);
        }
        else
        {
            if(sz < minSize[0])
                throw sim::exception("must have at least %d elements", minSize[0]);
            if(sz > maxSize[0])
                throw sim::exception("must have at most %d elements", maxSize[0]);
        }
    }

    void validateSize(size_t dim, size_t sz) const
    {
        if(dim >= minSize.size() || dim >= maxSize.size()) return;
        if(minSize[dim] == maxSize[dim])
        {
            if(sz != minSize[dim])
                throw sim::exception("dimension %d must have exactly %d elements", dim + 1, minSize[dim]);
        }
        else
        {
            if(sz < minSize[dim])
                throw sim::exception("dimension %d must have at least %d elements", dim + 1, minSize[dim]);
            if(sz > maxSize[dim])
                throw sim::exception("dimension %d must have at most %d elements", dim + 1, maxSize[dim]);
        }
    }

    template<typename T>
    void validateSize(const std::vector<T> &szs) const
    {
        size_t n = std::min(minSize.size(), maxSize.size());
        if(n && szs.size() != n)
            throw sim::exception("incorrect dimension count: %d (should be %d)", szs.size(), n);
        for(size_t dim = 0; dim < n; dim++)
            validateSize(dim, szs.at(dim));
    }
};

struct WriteOptions
{
    void *dummy{nullptr};
};

static void readFromStack(TypeTag_bool, sim::handle_t stackHandle, bool *value, const ReadOptions &rdopt = {})
{
    bool v;
    if(sim::getStackBoolValue(stackHandle, &v) == 1)
    {
        *value = v;
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected bool");
    }
}

static void readFromStack(TypeTag_int, sim::handle_t stackHandle, int *value, const ReadOptions &rdopt = {})
{
    int v;
    if(sim::getStackInt32Value(stackHandle, &v) == 1)
    {
        *value = v;
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected int");
    }
}

static void readFromStack(TypeTag_long, sim::handle_t stackHandle, sim::long_t *value, const ReadOptions &rdopt = {})
{
    sim::long_t v;
    if(sim::getStackInt64Value(stackHandle, &v) == 1)
    {
        *value = v;
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected int64");
    }
}

static void readFromStack(TypeTag_handle, sim::handle_t stackHandle, sim::handleproperty_t *value, const ReadOptions &rdopt = {})
{
    sim::handleproperty_t v;
    if(sim::getStackHandleValue(stackHandle, &v) == 1)
    {
        *value = v;
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected handle");
    }
}

static void readFromStack(TypeTag_float, sim::handle_t stackHandle, float *value, const ReadOptions &rdopt = {})
{
    float v;
    if(sim::getStackFloatValue(stackHandle, &v) == 1)
    {
        *value = v;
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected float");
    }
}

static void readFromStack(TypeTag_double, sim::handle_t stackHandle, double *value, const ReadOptions &rdopt = {})
{
    double v;
    if(sim::getStackDoubleValue(stackHandle, &v) == 1)
    {
        *value = v;
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected double");
    }
}

static void readFromStack(TypeTag_string, sim::handle_t stackHandle, std::string *value, const ReadOptions &rdopt = {})
{
    std::string v;
    if(sim::getStackStringValue(stackHandle, &v) == 1)
    {
        *value = v;
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected string");
    }
}

static void readFromStack(TypeTag_buffer, sim::handle_t stackHandle, std::string *value, const ReadOptions &rdopt = {})
{
    std::string v;
    if(sim::getStackStringValue(stackHandle, &v) == 1)
    {
        *value = v;
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected buffer");
    }
}

static void readFromStack(TypeTag_func, sim::handle_t stackHandle, std::string *value, const ReadOptions &rdopt = {})
{
    std::string v;
    if(sim::getStackStringValue(stackHandle, &v) == 1)
    {
        *value = v;
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected func");
    }
}

template<typename TypeTag, typename T>
static void readFromStack(TypeTag, sim::handle_t stackHandle, std::optional<T> *value, const ReadOptions &rdopt = {})
{
    if(sim::getStackItemType(stackHandle, -1) == sim_stackitem_null)
    {
        *value = std::nullopt;
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        T v;
        readFromStack(TypeTag{}, stackHandle, &v, rdopt); // will call sim::popStackItem() by itself
        *value = v;
    }
}

template<typename ItemTypeTag, typename T>
static void readFromStack(TypeTag_table<ItemTypeTag>, sim::handle_t stackHandle, std::vector<T> *vec, const ReadOptions &rdopt = {})
{
    int sz = sim::getStackTableInfo(stackHandle, 0);
    if(sz < 0)
        throw sim::exception("expected array (simGetStackTableInfo(stackHandle, 0) returned %d)", sz);

    rdopt.validateTableSize(sz);

    int oldsz = sim::getStackSize(stackHandle);
    sim::unfoldStackTable(stackHandle);
    int sz1 = (sim::getStackSize(stackHandle) - oldsz + 1) / 2;
    if(sz != sz1)
        throw std::runtime_error("simUnfoldStackTable unpacked more elements than simGetStackTableInfo reported");

    vec->resize(sz);

    for(int i = 0; i < sz; i++)
    {
        sim::moveStackItemToTop(stackHandle, oldsz - 1);
        int j;
        readFromStack(TypeTag_int{}, stackHandle, &j);
        sim::moveStackItemToTop(stackHandle, oldsz - 1);
        if constexpr(std::is_same<T, bool>::value)
        {
            T v;
            readFromStack(ItemTypeTag{}, stackHandle, &v);
            (*vec)[i] = v;
        }
        else
        {
            readFromStack(ItemTypeTag{}, stackHandle, &vec->at(i));
        }
    }
}

template<typename ItemTypeTag, typename T>
static void readFromStack(TypeTag_table<ItemTypeTag>, sim::handle_t stackHandle, std::vector<T> *vec, int (*f)(sim::handle_t, std::vector<T>*), const ReadOptions &rdopt = {})
{
    int sz = sim::getStackTableInfo(stackHandle, 0);
    if(sz < 0)
        throw sim::exception("expected array (simGetStackTableInfo(stackHandle, 0) returned %d)", sz);

    rdopt.validateTableSize(sz);

    int chk = sim::getStackTableInfo(stackHandle, 2);
    if(chk != 1)
        throw sim::exception("table contains non-numbers (simGetStackTableInfo(stackHandle, 2) returned %d)", chk);

    vec->resize(sz);

    int ret = f(stackHandle, vec);
    if(ret != 1)
        throw sim::exception("readFunc error %d", ret);

    sim::popStackItem(stackHandle, 1);
}

template<>
void readFromStack(TypeTag_table<TypeTag_float> t, sim::handle_t stackHandle, std::vector<float> *vec, const ReadOptions &rdopt)
{
    readFromStack(t, stackHandle, vec, sim::getStackFloatTable, rdopt);
}

template<>
void readFromStack(TypeTag_table<TypeTag_double> t, sim::handle_t stackHandle, std::vector<double> *vec, const ReadOptions &rdopt)
{
    readFromStack(t, stackHandle, vec, sim::getStackDoubleTable, rdopt);
}

template<>
void readFromStack(TypeTag_table<TypeTag_int> t, sim::handle_t stackHandle, std::vector<int> *vec, const ReadOptions &rdopt)
{
    readFromStack(t, stackHandle, vec, sim::getStackInt32Table, rdopt);
}

template<>
void readFromStack(TypeTag_table<TypeTag_long> t, sim::handle_t stackHandle, std::vector<sim::long_t> *vec, const ReadOptions &rdopt)
{
    readFromStack(t, stackHandle, vec, sim::getStackInt64Table, rdopt);
}

template<>
void readFromStack(TypeTag_table<TypeTag_handle> t, sim::handle_t stackHandle, std::vector<sim::handleproperty_t> *vec, const ReadOptions &rdopt)
{
#if 0
    // NO, this would call simGetStackTableInfo and fail!
    readFromStack(t, stackHandle, vec, sim::getStackHandleTable, rdopt);
#else
    int ret = sim::getStackHandleTable(stackHandle, vec);
    if(ret != 1)
        throw sim::exception("expected handle table (error %d)", ret);

    rdopt.validateTableSize(vec->size());
    sim::popStackItem(stackHandle, 1);
#endif
}

template<typename ItemTypeTag, typename T, size_t N>
static void readFromStack(TypeTag_table<ItemTypeTag>, sim::handle_t stackHandle, std::array<T, N> *arr, const ReadOptions &rdopt = {})
{
    std::vector<T> vec;
    readFromStack(TypeTag_table<ItemTypeTag>{}, stackHandle, &vec, rdopt);
    if(vec.size() != N)
        throw sim::exception("must have exactly %d elements", int(N));
    for(size_t i = 0; i < N; i++)
        (*arr)[i] = vec[i];
}

template<typename ItemTypeTag, typename T>
static void readFromStack(TypeTag_grid<ItemTypeTag>, sim::handle_t stackHandle, Grid<T> *grid, const ReadOptions &rdopt = {})
{
    try
    {
        int info = sim::getStackTableInfo(stackHandle, 0);
        if(info != sim_stack_table_map && info != sim_stack_table_empty)
        {
            throw sim::exception("expected a map");
        }

        int oldsz = sim::getStackSize(stackHandle);
        sim::unfoldStackTable(stackHandle);
        int numItems = (sim::getStackSize(stackHandle) - oldsz + 1) / 2;

        std::set<std::string> requiredFields{"dims", "data"};

        while(numItems >= 1)
        {
            sim::moveStackItemToTop(stackHandle, oldsz - 1); // move key to top
            std::string key;
            readFromStack(TypeTag_string{}, stackHandle, &key);

            sim::moveStackItemToTop(stackHandle, oldsz - 1); // move value to top
            try
            {
                if(0) {}
                else if(key == "dims")
                {
                    readFromStack(TypeTag_table<TypeTag_int>{}, stackHandle, &grid->dims, ReadOptions().setBounds(0, 1, -1));
                }
                else if(key == "data")
                {
                    readFromStack(TypeTag_table<ItemTypeTag>{}, stackHandle, &grid->data, ReadOptions());
                }
                else
                {
                    throw sim::exception("unexpected key");
                }
            }
            catch(std::exception &ex)
            {
                throw sim::exception("field '%s': %s", key, ex.what());
            }

            requiredFields.erase(key);
            numItems = (sim::getStackSize(stackHandle) - oldsz + 1) / 2;
        }

        for(const auto &field : requiredFields)
            throw sim::exception("missing required field '%s'", field);

        if(grid->dims.size() < 1)
            throw sim::exception("must have at least one dimension");

        size_t elemCount = 1;
        for(const int &i : grid->dims) elemCount *= i;
        if(grid->data.size() != elemCount)
            throw sim::exception("incorrect data length (expected %d elements)", elemCount);

        rdopt.validateSize(grid->dims);
    }
    catch(std::exception &ex)
    {
        throw sim::exception("readFromStack(Grid): %s", ex.what());
    }
}

static void readFromStack(TypeTag_vector3, sim::handle_t stackHandle, std::array<double, 3> *vec, const ReadOptions &rdopt = {})
{
    if(sim::getStackVector3Value(stackHandle, vec) == 1)
    {
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected vector3");
    }
}

#ifdef SIM_STUBS_GEN_EIGEN

static void readFromStack(TypeTag_vector3, sim::handle_t stackHandle, Eigen::Vector3d *vec, const ReadOptions &rdopt = {})
{
    std::array<double, 3> v;
    if(sim::getStackVector3Value(stackHandle, &v) == 1)
    {
        (*vec)[0] = v[0];
        (*vec)[1] = v[1];
        (*vec)[2] = v[2];
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected vector3");
    }
}

#endif // SIM_STUBS_GEN_EIGEN

static void readFromStack(TypeTag_vector, sim::handle_t stackHandle, std::vector<double> *vec, const ReadOptions &rdopt = {})
{
    int rows = -1, cols = -1;
    if(sim::getStackMatrixValue(stackHandle, vec, &rows, &cols) == 1)
    {
        if(cols == 1)
        {
            sim::popStackItem(stackHandle, 1);
        }
        else throw sim::exception("expected vector (got a matrix with more than one column)");
    }
    else
    {
        throw sim::exception("expected vector");
    }
}

#ifdef SIM_STUBS_GEN_EIGEN

static void readFromStack(TypeTag_vector, sim::handle_t stackHandle, Eigen::VectorXd *vec, const ReadOptions &rdopt = {})
{
    std::vector<double> v;
    int rows = -1, cols = -1;
    if(sim::getStackMatrixValue(stackHandle, &v, &rows, &cols) == 1)
    {
        if(cols == 1)
        {
            vec->resize(rows);
            for(int i = 0; i < rows; i++)
                (*vec)[i] = v[i];
            sim::popStackItem(stackHandle, 1);
        }
        else throw sim::exception("expected vector (got a matrix with more than one column)");
    }
    else
    {
        throw sim::exception("expected vector");
    }
}

#endif // SIM_STUBS_GEN_EIGEN

static void readFromStack(TypeTag_matrix, sim::handle_t stackHandle, std::pair<std::array<int, 2>, std::vector<double>> *mtx, const ReadOptions &rdopt = {})
{
    if(sim::getStackMatrixValue(stackHandle, &mtx->second, &mtx->first[0], &mtx->first[1]) == 1)
    {
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected matrix");
    }
}

#ifdef SIM_STUBS_GEN_EIGEN

static void readFromStack(TypeTag_matrix, sim::handle_t stackHandle, Eigen::MatrixXd *mtx, const ReadOptions &rdopt = {})
{
    std::pair<std::array<int, 2>, std::vector<double>> m;
    if(sim::getStackMatrixValue(stackHandle, &m.second, &m.first[0], &m.first[1]) == 1)
    {
        const int rows = m.first[0];
        const int cols = m.first[1];
        mtx->resize(rows, cols);

        // Inverse of the writeToStack flattening: row-major fill.
        std::size_t k = 0;
        for(int i = 0; i < rows; ++i)
        {
            for(int j = 0; j < cols; ++j)
            {
                (*mtx)(i, j) = m.second[k++];
            }
        }

        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected matrix");
    }
}

#endif // SIM_STUBS_GEN_EIGEN

static void readFromStack(TypeTag_quaternion, sim::handle_t stackHandle, std::array<double, 4> *q, const ReadOptions &rdopt = {})
{
    if(sim::getStackQuaternionValue(stackHandle, q) == 1)
    {
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected quaternion");
    }
}

#ifdef SIM_STUBS_GEN_EIGEN

static void readFromStack(TypeTag_quaternion, sim::handle_t stackHandle, Eigen::Quaterniond *q, const ReadOptions &rdopt = {})
{
    std::array<double, 4> qxyzw;
    if(sim::getStackQuaternionValue(stackHandle, &qxyzw) == 1)
    {
        // note about quaternion order: Eigen=WXYZ, CoppeliaSim=XYZW
        q->w() = qxyzw[3];
        q->x() = qxyzw[0];
        q->y() = qxyzw[1];
        q->z() = qxyzw[2];
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected quaternion");
    }
}

#endif // SIM_STUBS_GEN_EIGEN

static void readFromStack(TypeTag_pose, sim::handle_t stackHandle, std::pair<std::array<double, 3>, std::array<double, 4>> *p, const ReadOptions &rdopt = {})
{
    std::array<double, 7> p7;
    if(sim::getStackPoseValue(stackHandle, &p7) == 1)
    {
        p->first[0] = p7[0];
        p->first[1] = p7[1];
        p->first[2] = p7[2];
        p->second[0] = p7[3];
        p->second[1] = p7[4];
        p->second[2] = p7[5];
        p->second[3] = p7[6];
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected pose");
    }
}

#ifdef SIM_STUBS_GEN_EIGEN

static void readFromStack(TypeTag_pose, sim::handle_t stackHandle, std::pair<Eigen::Vector3d, Eigen::Quaterniond> *p, const ReadOptions &rdopt = {})
{
    std::array<double, 7> p7;
    if(sim::getStackPoseValue(stackHandle, &p7) == 1)
    {
        p->first.x() = p7[0];
        p->first.y() = p7[1];
        p->first.z() = p7[2];
        // note about quaternion order: Eigen=WXYZ, CoppeliaSim=XYZW
        p->second.w() = p7[6];
        p->second.x() = p7[3];
        p->second.y() = p7[4];
        p->second.z() = p7[5];
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected pose");
    }
}

#endif // SIM_STUBS_GEN_EIGEN

static void readFromStack(TypeTag_color, sim::handle_t stackHandle, std::array<float, 4> *c, const ReadOptions &rdopt = {})
{
    if(sim::getStackColorValue(stackHandle, c) == 1)
    {
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected color");
    }
}

#ifdef SIM_STUBS_GEN_EIGEN

static void readFromStack(TypeTag_color, sim::handle_t stackHandle, Eigen::Vector4f *c, const ReadOptions &rdopt = {})
{
    std::array<float, 4> color;
    if(sim::getStackColorValue(stackHandle, &color) == 1)
    {
        (*c)[0] = color[0];
        (*c)[1] = color[1];
        (*c)[2] = color[2];
        (*c)[3] = color[3];
        sim::popStackItem(stackHandle, 1);
    }
    else
    {
        throw sim::exception("expected color");
    }
}

#endif // SIM_STUBS_GEN_EIGEN

static void readFromStack(sim::handle_t stackHandle, bool *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_bool{}, stackHandle, value, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, int *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_int{}, stackHandle, value, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, sim::long_t *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_long{}, stackHandle, value, rdopt);
}

/* sim::handleproperty_t == sim::long_t
static void readFromStack(sim::handle_t stackHandle, sim::handleproperty_t *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_handle{}, stackHandle, value, rdopt);
}
*/

static void readFromStack(sim::handle_t stackHandle, float *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_float{}, stackHandle, value, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, double *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_double{}, stackHandle, value, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, std::string *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_string{}, stackHandle, value, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, std::optional<int> *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_int{}, stackHandle, value, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, std::optional<sim::long_t> *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_long{}, stackHandle, value, rdopt);
}

/* sim::handleproperty_t == sim::long_t
static void readFromStack(sim::handle_t stackHandle, std::optional<sim::handleproperty_t> *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_handle{}, stackHandle, value, rdopt);
}
*/

static void readFromStack(sim::handle_t stackHandle, std::optional<float> *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_float{}, stackHandle, value, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, std::optional<double> *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_double{}, stackHandle, value, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, std::optional<std::string> *value, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_string{}, stackHandle, value, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, std::vector<float> *vec, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_table<TypeTag_float>{}, stackHandle, vec, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, std::vector<double> *vec, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_table<TypeTag_double>{}, stackHandle, vec, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, std::vector<int> *vec, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_table<TypeTag_int>{}, stackHandle, vec, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, std::vector<std::string> *vec, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_table<TypeTag_string>{}, stackHandle, vec, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, Grid<double> *grid, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_grid<TypeTag_double>{}, stackHandle, grid, rdopt);
}

#ifdef SIM_STUBS_GEN_EIGEN

static void readFromStack(sim::handle_t stackHandle, Eigen::Vector3d *vec, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_vector3{}, stackHandle, vec, rdopt);
}

static void readFromStack(sim::handle_t stackHandle, Eigen::Quaterniond *q, const ReadOptions &rdopt = {})
{
    readFromStack(TypeTag_quaternion{}, stackHandle, q, rdopt);
}

#endif // SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_bool, const bool &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushBoolOntoStack(stackHandle, value);
}

static void writeToStack(TypeTag_int, const int &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushInt32OntoStack(stackHandle, value);
}

static void writeToStack(TypeTag_long, const sim::long_t &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushInt64OntoStack(stackHandle, value);
}

static void writeToStack(TypeTag_handle, const sim::handleproperty_t &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushHandleOntoStack(stackHandle, value);
}

static void writeToStack(TypeTag_float, const float &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushFloatOntoStack(stackHandle, value);
}

static void writeToStack(TypeTag_double, const double &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushDoubleOntoStack(stackHandle, value);
}

static void writeToStack(TypeTag_string, const std::string &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushStringOntoStack(stackHandle, value);
}

static void writeToStack(TypeTag_buffer, const std::string &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushBufferOntoStack(stackHandle, value);
}

static void writeToStack(TypeTag_func, const std::string &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushStringOntoStack(stackHandle, value);
}

template<typename TypeTag, typename T>
static void writeToStack(TypeTag, const std::optional<T> &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    if(!value)
    {
        sim::pushNullOntoStack(stackHandle);
        return;
    }

    writeToStack(TypeTag{}, *value, stackHandle, wropt);
}

template<typename ItemTypeTag, typename T>
static void writeToStack(TypeTag_table<ItemTypeTag>, const std::vector<T> &vec, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushTableOntoStack(stackHandle);
    for(size_t i = 0; i < vec.size(); i++)
    {
        writeToStack(TypeTag_int{}, int(i + 1), stackHandle);
        writeToStack(ItemTypeTag{}, vec.at(i), stackHandle);
        sim::insertDataIntoStackTable(stackHandle);
    }
}

template<>
void writeToStack(TypeTag_table<TypeTag_float>, const std::vector<float> &vec, sim::handle_t stackHandle, const WriteOptions &wropt)
{
    sim::pushFloatTableOntoStack(stackHandle, vec);
}

template<>
void writeToStack(TypeTag_table<TypeTag_double>, const std::vector<double> &vec, sim::handle_t stackHandle, const WriteOptions &wropt)
{
    sim::pushDoubleTableOntoStack(stackHandle, vec);
}

template<>
void writeToStack(TypeTag_table<TypeTag_int>, const std::vector<int> &vec, sim::handle_t stackHandle, const WriteOptions &wropt)
{
    sim::pushInt32TableOntoStack(stackHandle, vec);
}

template<>
void writeToStack(TypeTag_table<TypeTag_long>, const std::vector<sim::long_t> &vec, sim::handle_t stackHandle, const WriteOptions &wropt)
{
    sim::pushInt64TableOntoStack(stackHandle, vec);
}

template<>
void writeToStack(TypeTag_table<TypeTag_handle>, const std::vector<sim::handleproperty_t> &vec, sim::handle_t stackHandle, const WriteOptions &wropt)
{
    sim::pushHandleTableOntoStack(stackHandle, vec);
}

template<typename ItemTypeTag, typename T, size_t N>
static void writeToStack(TypeTag_table<ItemTypeTag>, const std::array<T, N> &arr, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    std::vector<T> vec(arr.begin(), arr.end());
    writeToStack(TypeTag_table<ItemTypeTag>{}, vec, stackHandle, wropt);
}

template<typename ItemTypeTag, typename T>
static void writeToStack(TypeTag_grid<ItemTypeTag>, const Grid<T> &grid, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    try
    {
        sim::pushTableOntoStack(stackHandle);
        try
        {
            writeToStack(TypeTag_string{}, std::string{"dims"}, stackHandle);
            writeToStack(TypeTag_table<TypeTag_int>{}, grid.dims, stackHandle);
            sim::insertDataIntoStackTable(stackHandle);
        }
        catch(std::exception &ex)
        {
            throw sim::exception("field 'dims': %s", ex.what());
        }
        try
        {
            writeToStack(TypeTag_string{}, std::string{"data"}, stackHandle);
            writeToStack(TypeTag_table<ItemTypeTag>{}, grid.data, stackHandle);
            sim::insertDataIntoStackTable(stackHandle);
        }
        catch(std::exception &ex)
        {
            throw sim::exception("field 'data': %s", ex.what());
        }
    }
    catch(std::exception &ex)
    {
        throw sim::exception("writeToStack(Grid): %s", ex.what());
    }
}

static void writeToStack(TypeTag_vector3, const std::array<double, 3> &vec, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushVector3OntoStack(stackHandle, vec);
}

#ifdef SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_vector3, const Eigen::Vector3d &vec, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    std::array<double, 3> v;
    v[0] = vec.x();
    v[1] = vec.y();
    v[2] = vec.z();
    sim::pushVector3OntoStack(stackHandle, v);
}

#endif // SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_vector, const std::vector<double> &vec, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushMatrixOntoStack(stackHandle, vec, static_cast<int>(vec.size()), 1);
}

#ifdef SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_vector, const Eigen::VectorXd &vec, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    std::vector<double> v(static_cast<size_t>(vec.size()));
    for(Eigen::Index i = 0; i < vec.size(); i++)
        v[static_cast<size_t>(i)] = vec[i];
    sim::pushMatrixOntoStack(stackHandle, v, static_cast<int>(v.size()), 1);
}

static void writeToStack(const Eigen::VectorXd &vec, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_vector{}, vec, stackHandle, wropt);
}

#endif // SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_matrix, const std::pair<std::array<int, 2>, std::vector<double>> &mtx, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushMatrixOntoStack(stackHandle, mtx.second, mtx.first[0], mtx.first[1]);
}

#ifdef SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_matrix, const Eigen::MatrixXd &q, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    // Flatten row-major, matching the {rows, cols} pair convention of the
    // non-Eigen overload. (CoppeliaSim's matrix API is row-major.)
    const int rows = static_cast<int>(q.rows());
    const int cols = static_cast<int>(q.cols());
    std::vector<double> data;
    data.reserve(static_cast<size_t>(rows) * static_cast<size_t>(cols));
    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            data.push_back(q(i, j));
        }
    }
    sim::pushMatrixOntoStack(stackHandle, data, rows, cols);
}

#endif // SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_quaternion, const std::array<double, 4> &q, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushQuaternionOntoStack(stackHandle, q);
}

#ifdef SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_quaternion, const Eigen::Quaterniond &q, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    // note about quaternion order: Eigen=WXYZ, CoppeliaSim=XYZW
    std::array<double, 4> qxyzw;
    qxyzw[0] = q.x();
    qxyzw[1] = q.y();
    qxyzw[2] = q.z();
    qxyzw[3] = q.w();
    sim::pushQuaternionOntoStack(stackHandle, qxyzw);
}

#endif // SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_pose, const std::pair<std::array<double, 3>, std::array<double, 4>> &p, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    std::array<double, 7> p7;
    p7[0] = p.first[0];
    p7[1] = p.first[1];
    p7[2] = p.first[2];
    p7[3] = p.second[0];
    p7[4] = p.second[1];
    p7[5] = p.second[2];
    p7[6] = p.second[3];
    sim::pushPoseOntoStack(stackHandle, p7);
}

#ifdef SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_pose, const std::pair<Eigen::Vector3d, Eigen::Quaterniond> &p, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    std::array<double, 7> p7;
    p7[0] = p.first.x();
    p7[1] = p.first.y();
    p7[2] = p.first.z();
    // note about quaternion order: Eigen=WXYZ, CoppeliaSim=XYZW
    p7[3] = p.second.x();
    p7[4] = p.second.y();
    p7[5] = p.second.z();
    p7[6] = p.second.w();
    sim::pushPoseOntoStack(stackHandle, p7);
}

#endif // SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_color, const std::array<float, 4> &color, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    sim::pushColorOntoStack(stackHandle, color);
}

#ifdef SIM_STUBS_GEN_EIGEN

static void writeToStack(TypeTag_color, const Eigen::Vector4f &q, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    std::array<float, 4> color;
    color[0] = q[0];
    color[1] = q[1];
    color[2] = q[2];
    color[3] = q[3];
    sim::pushColorOntoStack(stackHandle, color);
}

#endif // SIM_STUBS_GEN_EIGEN

static void writeToStack(const bool &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_bool{}, value, stackHandle, wropt);
}

static void writeToStack(const int &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_int{}, value, stackHandle, wropt);
}

static void writeToStack(const sim::long_t &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_long{}, value, stackHandle, wropt);
}

/* sim::handleproperty_t == sim::long_t
static void writeToStack(const sim::handleproperty_t &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_handle{}, value, stackHandle, wropt);
}
*/

static void writeToStack(const float &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_float{}, value, stackHandle, wropt);
}

static void writeToStack(const double &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_double{}, value, stackHandle, wropt);
}

static void writeToStack(const std::string &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_string{}, value, stackHandle, wropt);
}

static void writeToStack(const std::optional<int> &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_int{}, value, stackHandle, wropt);
}

static void writeToStack(const std::optional<sim::long_t> &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_long{}, value, stackHandle, wropt);
}

/* sim::handleproperty_t == sim::long_t
static void writeToStack(const std::optional<sim::handleproperty_t> &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_handle{}, value, stackHandle, wropt);
}
*/

static void writeToStack(const std::optional<float> &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_float{}, value, stackHandle, wropt);
}

static void writeToStack(const std::optional<double> &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_double{}, value, stackHandle, wropt);
}

static void writeToStack(const std::optional<std::string> &value, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_string{}, value, stackHandle, wropt);
}

static void writeToStack(const std::vector<float> &vec, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_table<TypeTag_float>{}, vec, stackHandle, wropt);
}

static void writeToStack(const std::vector<double> &vec, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_table<TypeTag_double>{}, vec, stackHandle, wropt);
}

static void writeToStack(const std::vector<int> &vec, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_table<TypeTag_int>{}, vec, stackHandle, wropt);
}

static void writeToStack(const std::vector<std::string> &vec, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_table<TypeTag_string>{}, vec, stackHandle, wropt);
}

static void writeToStack(const Grid<double> &grid, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_grid<TypeTag_double>{}, grid, stackHandle, wropt);
}

#ifdef SIM_STUBS_GEN_EIGEN

static void writeToStack(const Eigen::Vector3d &vec, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_vector3{}, vec, stackHandle, wropt);
}

static void writeToStack(const Eigen::Quaterniond &q, sim::handle_t stackHandle, const WriteOptions &wropt = {})
{
    writeToStack(TypeTag_quaternion{}, q, stackHandle, wropt);
}

#endif // SIM_STUBS_GEN_EIGEN
