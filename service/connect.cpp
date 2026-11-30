/* -*- c++ -*- */
///////////////////////////////////////////
// Connect
// -------------------------------------
// file       : connect.cpp
// author     : Ben Kietzman
// begin      : 2026-11-30
// copyright  : Ben Kietzman
// email      : ben@kietzman.org
///////////////////////////////////////////
/*! \file connect.cpp
* \brief Connect
*
* Tests socket connectivity.
*/
#include <iostream>
#include <list>
#include <sstream>
#include <string>
using namespace std;
#include <Json>
#include <Utility>
using namespace common;
#include "include/functions"

int main(int argc, char *argv[])
{
  bool bProcessed = false;
  Json *ptJson;
  list<Json *> request, response;
  string strError;
  Utility utility(strError);

  loadRequest(request);
  if (request.size() == 1)
  {
    ptJson = new Json(request.front());
    if (!ptJson->empty({"Server"}))
    {
      if (!ptJson->empty({"Port"}))
      {
        int fdSocket;
        size_t unProxyTimeout = 5000, unSocketTimeout = 5000;
        string strProxyPort = ptJson->val({"ProxyPort"}), strProxyServer = ptJson->val({"ProxyServer"});
        if (!ptJson->empty({"ProxyTimeout"}))
        {
          stringstream ssProxyTimeout(ptJson->m["ProxyTimeout"]->v);
          ssProxyTimeout >> unProxyTimeout;
        }
        if (!ptJson->empty({"SocketTimeout"}))
        {
          stringstream ssSocketTimeout(ptJson->m["SocketTimeout"]->v);
          ssSocketTimeout >> unSocketTimeout;
        }
        if (utility.connect(ptJson->m["Server"]->v, ptJson->m["Port"]->v, strProxyServer, strProxyPort, fdSocket, strError, unSocketTimeout, unProxyTimeout))
        {
          bProcessed = true;
          close(fdSocket);
        }
      }
      else
      {
        strError = "Please provide the Port.";
      }
    }
    else
    {
      strError = "Please provide the Server.";
    }
  }
  else
  {
    ptJson = new Json;
    strError = "Invalid number of lines in the request.";
  }
  for (auto &i : request)
  {
    delete i;
  }
  request.clear();
  ptJson->insert("Status", (string)((bProcessed)?"okay":"error"));
  if (!strError.empty())
  {
    ptJson->insert("Error", strError);
  }
  cout << ptJson << endl;
  delete ptJson;
  for (auto &i : response)
  {
    cout << i << endl;
    delete i;
  }
  response.clear();

  return 0;
}
