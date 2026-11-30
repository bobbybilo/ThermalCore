#include <array>
#include <iostream>
#include <cassert>
int main(){using Grid=std::array<std::array<double,21>,21>;Grid a{};a[10][10]=100;for(int t=0;t<100;t++){Grid b{};for(int i=1;i<20;i++)for(int j=1;j<20;j++)b[i][j]=a[i][j]+.2*(a[i-1][j]+a[i+1][j]+a[i][j-1]+a[i][j+1]-4*a[i][j]);a=b;}assert(a[10][10]>0&&a[10][10]<100);for(auto row:a){for(auto x:row)std::cout<<x<<' ';std::cout<<'\n';}}
