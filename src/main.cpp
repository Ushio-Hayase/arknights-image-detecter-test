#include <filesystem>
#include <iostream>
#include <map>
#include <opencv2/opencv.hpp>

namespace fs = std::filesystem;

std::string img_extensions[3] = {"jpg", "jpeg", "png"};

int main()
{
    fs::path data_path{"test"};
    if (data_path.empty())
    {
        std::cerr << "can't find test data path" << std::endl;
        return 1;
    }

    std::vector<cv::Mat> source_imgs;
    std::unordered_map<std::string, cv::Mat> target_imgs;

    std::unordered_map<std::string, std::vector<cv::Point>> coors;

    for (const auto& file : fs::directory_iterator{data_path / "source"})
    {
        std::string path = file.path().string();
        cv::Mat img = cv::imread(path);
        if (img.empty()) continue;

        source_imgs.emplace_back(img);
    }

    for (const auto& file : fs::directory_iterator{data_path / "target"})
    {
        const auto& path = file.path();
        cv::Mat img = cv::imread(path.string());
        if (img.empty()) continue;

        target_imgs.insert({path.filename().string(), img});
        coors.insert({path.filename().string(), {}});
    }

    for (const auto& src_img : source_imgs)
    {
        int len = target_imgs.size();
        for (const auto& tgt_img : target_imgs)
        {
            cv::Mat img_result;

            cv::matchTemplate(src_img, tgt_img.second, img_result,
                              cv::TM_CCORR_NORMED);

            double max_val = 0;
            cv::Point max_loc;

            cv::normalize(img_result, img_result, 0, 1, cv::NORM_MINMAX);
            cv::minMaxLoc(img_result, nullptr, &max_val, nullptr, &max_loc);

            if (max_val >= 0.8) coors[tgt_img.first].emplace_back(max_loc);
        }
    }

    for (const auto& tgt_coor_arr : coors)
    {
        std::cout << "target name : " << tgt_coor_arr.first << std::endl;

        for (const auto& coor : tgt_coor_arr.second)
        {
            std::cout << "X: " << coor.x << " Y: " << coor.y << std::endl;
        }
        std::cout << std::endl;
    }
}