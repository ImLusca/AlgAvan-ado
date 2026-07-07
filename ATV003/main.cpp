#include <iostream>
#include <unordered_map>

int main()
{
  int nServers, nCommands;
  std::unordered_map<std::string, std::string> serversByip;

  std::cin >> nServers >> nCommands;

  while (nServers--)
  {
    std::string serverName, serverIp;

    std::cin >> serverName >> serverIp;

    serversByip.insert({serverIp, serverName});
  }

  while (nCommands--)
  {
    std::string command, ipAddress, serverName;
    std::cin >> command >> ipAddress;

    ipAddress.pop_back();

    std::cout << command << " " << ipAddress << "; #" << serversByip[ipAddress] << std::endl;
  }

  return 0;
}