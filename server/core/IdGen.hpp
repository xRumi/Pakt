
template <typename T>
T nextId() {
    static T id{1};
    return id++;
}

template <typename T>
T operator++(T& id, int) {
    T prevId = id;
    id = static_cast<T>(static_cast<int>(id) + 1);
    return prevId;
}