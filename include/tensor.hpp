#include <memory>
#include <vector>
#include <span>
#include <cstddef>

class Tensor {
private:
    std::shared_ptr<float[]> data;
    std::vector<std::size_t> dimensions;
    
public:
    Tensor(std::span<const std::size_t> dimensions) :
        dimensions(dimensions.begin(), dimensions.end()) 
    {
        data = std::make_shared<float[]>(this->size());
    }


    std::size_t size() const noexcept {
        std::size_t res{1};
        std::size_t n{dims()};
        
        for (std::size_t i{0}; i < n; ++i) {
            std::size_t dimension = dimensions[i];
            if (res >= (std::numeric_limits<std::size_t>::max() / dimension) {
                throw std::overflow_error;
            }
            res *= dimension;
        }
        
        return res;
    }
    
    std::size_t dims() const {
        return dimensions.size();
    }
    
    std::span<const std::size_t> shape() const noexcept {
        return dimensions;
    }
};
